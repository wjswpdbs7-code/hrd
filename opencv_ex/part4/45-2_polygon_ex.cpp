#include <iostream>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

using namespace std;
using namespace cv;

// 카메라 영상에서 객체의 외곽선을 찾고, approxPolyDP로 폴리곤을 만들어
// 특정 객체를 확인하는 예제입니다.
//
// 핵심 흐름
// 1. 카메라 영상 입력
// 2. grayscale + blur
// 3. Canny edge 검출
// 4. findContours로 외곽선 검출
// 5. approxPolyDP로 외곽선을 다각형으로 단순화
// 6. 꼭짓점 개수/면적/원형도 기준으로 객체 표시
//
// 조작
// ESC/q : 종료
// 1     : 모든 폴리곤 표시
// 2     : 삼각형만 표시
// 3     : 사각형만 표시
// 4     : 오각형만 표시
// 5     : 원형에 가까운 객체만 표시
// m     : Edge 창 on/off
// r     : 녹화 시작/중지

const int cam_w = 640;
const int cam_h = 480;
const int target_fps = 30;

int low_th = 60;
int high_th = 160;
int blur_size = 3;          // 홀수로 보정해서 사용
int min_area = 900;         // 너무 작은 객체 무시
int approx_rate = 2;        // arcLength * approx_rate / 100.0
int target_mode = 0;        // 0 all, 3 triangle, 4 rectangle, 5 pentagon, 6 circle-like
int show_edge = 1;
int mirror_mode = 1;

static void on_trackbar(int, void *) {}

static void create_control_window()
{
    namedWindow("Polygon Controls", WINDOW_NORMAL);
    createTrackbar("Edge low", "Polygon Controls", &low_th, 255, on_trackbar);
    createTrackbar("Edge high", "Polygon Controls", &high_th, 255, on_trackbar);
    createTrackbar("Blur", "Polygon Controls", &blur_size, 20, on_trackbar);
    createTrackbar("Ignore small", "Polygon Controls", &min_area, 30000, on_trackbar);
    createTrackbar("Polygon detail", "Polygon Controls", &approx_rate, 10, on_trackbar);
    createTrackbar("Target 0all 3tri 4rect 5pent 6cir", "Polygon Controls", &target_mode, 6, on_trackbar);
    createTrackbar("Show edge", "Polygon Controls", &show_edge, 1, on_trackbar);
    createTrackbar("Mirror", "Polygon Controls", &mirror_mode, 1, on_trackbar);
}

static void normalize_values()
{
    if (low_th > high_th)
        swap(low_th, high_th);

    blur_size = max(0, blur_size);
    min_area = max(0, min_area);
    approx_rate = max(1, approx_rate);

    if (target_mode < 0)
        target_mode = 0;
    if (target_mode > 6)
        target_mode = 6;
}

static void draw_text(Mat &img, const string &text, Point pos, Scalar color = Scalar(255, 255, 255), double scale = 0.55)
{
    putText(img, text, pos, FONT_HERSHEY_SIMPLEX, scale, Scalar(0, 0, 0), 3, LINE_AA);
    putText(img, text, pos, FONT_HERSHEY_SIMPLEX, scale, color, 1, LINE_AA);
}

static string shape_name(int vertices, double circularity)
{
    if (vertices == 3)
        return "TRIANGLE";
    if (vertices == 4)
        return "RECT/POLYGON";
    if (vertices == 5)
        return "PENTAGON";
    if (vertices >= 6 && circularity > 0.78)
        return "CIRCLE-LIKE";
    return "POLYGON";
}

static Scalar shape_color(int vertices, double circularity)
{
    if (vertices == 3)
        return Scalar(0, 255, 255);      // yellow
    if (vertices == 4)
        return Scalar(0, 255, 0);        // green
    if (vertices == 5)
        return Scalar(255, 0, 255);      // magenta
    if (vertices >= 6 && circularity > 0.78)
        return Scalar(255, 0, 0);        // blue
    return Scalar(0, 128, 255);          // orange
}

static bool is_target_object(int vertices, double circularity)
{
    if (target_mode == 0)
        return true;

    if (target_mode == 3)
        return vertices == 3;

    if (target_mode == 4)
        return vertices == 4;

    if (target_mode == 6)
        return vertices >= 6 && circularity > 0.78;

    // 그 외 숫자는 꼭짓점 개수를 직접 기준으로 사용합니다.
    return vertices == target_mode;
}

static void draw_polygon_info(Mat &frame, const vector<Point> &contour, const vector<Point> &approx)
{
    const int vertices = static_cast<int>(approx.size());
    const double area = contourArea(contour);
    const double length = arcLength(contour, true);
    const double circularity = length > 0.0 ? 4.0 * CV_PI * area / (length * length) : 0.0;

    const Scalar color = shape_color(vertices, circularity);
    const string name = shape_name(vertices, circularity);

    vector<vector<Point>> draw_poly = {approx};
    drawContours(frame, draw_poly, 0, color, 3, LINE_AA);

    // 꼭짓점 표시
    for (const Point &p : approx)
        circle(frame, p, 4, Scalar(0, 0, 255), FILLED, LINE_AA);

    Rect box = boundingRect(approx) & Rect(0, 0, frame.cols, frame.rows);
    Point center(box.x + box.width / 2, box.y + box.height / 2);
    circle(frame, center, 3, Scalar(255, 255, 255), FILLED, LINE_AA);

    string label = name + " v:" + to_string(vertices) +
                   " area:" + to_string(static_cast<int>(area)) +
                   " round:" + to_string(static_cast<int>(circularity * 100)) + "%";

    int y = max(25, box.y - 8);
    draw_text(frame, label, Point(box.x, y), color, 0.5);
}

int main()
{
    VideoCapture cap(0, CAP_V4L2);
    if (!cap.isOpened())
    {
        cerr << "카메라 열기 실패!" << endl;
        return -1;
    }

    // APC890W 등 USB 웹캠에서 FPS 저하를 줄이기 위해 MJPG를 명시합니다.
    cap.set(CAP_PROP_FOURCC, VideoWriter::fourcc('M', 'J', 'P', 'G'));
    cap.set(CAP_PROP_FRAME_WIDTH, cam_w);
    cap.set(CAP_PROP_FRAME_HEIGHT, cam_h);
    cap.set(CAP_PROP_FPS, target_fps);
    cap.set(CAP_PROP_BUFFERSIZE, 1);

    int real_w = static_cast<int>(cap.get(CAP_PROP_FRAME_WIDTH));
    int real_h = static_cast<int>(cap.get(CAP_PROP_FRAME_HEIGHT));
    double real_fps = cap.get(CAP_PROP_FPS) > 0 ? cap.get(CAP_PROP_FPS) : target_fps;
    int real_fourcc = static_cast<int>(cap.get(CAP_PROP_FOURCC));

    cout << "카메라 설정" << endl;
    cout << "  Size   : " << real_w << "x" << real_h << endl;
    cout << "  FPS    : " << real_fps << endl;
    cout << "  FOURCC : " << char(real_fourcc & 255)
         << char((real_fourcc >> 8) & 255)
         << char((real_fourcc >> 16) & 255)
         << char((real_fourcc >> 24) & 255) << endl;
    cout << endl;
    cout << "키 조작" << endl;
    cout << "  ESC/q : 종료" << endl;
    cout << "  1     : 모든 폴리곤" << endl;
    cout << "  2     : 삼각형" << endl;
    cout << "  3     : 사각형" << endl;
    cout << "  4     : 오각형" << endl;
    cout << "  5     : 원형에 가까운 객체" << endl;
    cout << "  m     : Edge 창 on/off" << endl;
    cout << "  r     : 녹화 시작/중지" << endl;

    create_control_window();
    namedWindow("Camera Polygon", WINDOW_NORMAL);
    namedWindow("Edge", WINDOW_NORMAL);

    Mat frame, gray, blur_img, edge;
    VideoWriter writer;
    bool recording = false;

    TickMeter tm;
    tm.start();
    int frame_count = 0;
    double display_fps = 0.0;

    while (true)
    {
        if (!cap.read(frame) || frame.empty())
        {
            cerr << "프레임 읽기 실패!" << endl;
            break;
        }

        if (mirror_mode)
            flip(frame, frame, 1);

        normalize_values();

        cvtColor(frame, gray, COLOR_BGR2GRAY);

        int ksize = blur_size;
        if (ksize > 0)
        {
            if (ksize % 2 == 0)
                ++ksize;
            GaussianBlur(gray, blur_img, Size(ksize, ksize), 0);
        }
        else
        {
            blur_img = gray;
        }

        Canny(blur_img, edge, low_th, high_th);

        // 끊어진 외곽선을 조금 이어주면 폴리곤 검출이 안정적입니다.
        Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
        morphologyEx(edge, edge, MORPH_CLOSE, kernel);

        vector<vector<Point>> contours;
        findContours(edge, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

        int detected_count = 0;
        for (const vector<Point> &contour : contours)
        {
            double area = contourArea(contour);
            if (area < min_area)
                continue;

            double peri = arcLength(contour, true);
            if (peri <= 0.0)
                continue;

            vector<Point> approx;
            approxPolyDP(contour, approx, peri * (approx_rate / 100.0), true);

            if (approx.size() < 3)
                continue;

            double circularity = 4.0 * CV_PI * area / (peri * peri);
            if (!is_target_object(static_cast<int>(approx.size()), circularity))
                continue;

            draw_polygon_info(frame, contour, approx);
            ++detected_count;
        }

        ++frame_count;
        if (frame_count % 10 == 0)
        {
            tm.stop();
            display_fps = 10.0 / tm.getTimeSec();
            tm.reset();
            tm.start();
        }

        string mode_text = "ALL";
        if (target_mode == 3)
            mode_text = "TRIANGLE";
        else if (target_mode == 4)
            mode_text = "RECT";
        else if (target_mode == 5)
            mode_text = "PENTAGON";
        else if (target_mode == 6)
            mode_text = "CIRCLE-LIKE";
        else if (target_mode > 0)
            mode_text = to_string(target_mode) + " vertices";

        draw_text(frame, "Polygon object check | Mode: " + mode_text +
                             " | Count: " + to_string(detected_count) +
                             " | FPS: " + to_string(display_fps).substr(0, 5),
                  Point(15, 28), Scalar(0, 255, 0));
        draw_text(frame, "Canny " + to_string(low_th) + "~" + to_string(high_th) +
                             " | Ignore small >= " + to_string(min_area) +
                             " | Detail " + to_string(approx_rate) + "%" +
                             " | REC: " + string(recording ? "ON" : "OFF"),
                  Point(15, frame.rows - 20), Scalar(255, 255, 255));

        imshow("Camera Polygon", frame);
        if (show_edge)
            imshow("Edge", edge);

        if (recording && writer.isOpened())
            writer.write(frame);

        int key = waitKey(1);
        if (key == 27 || key == 'q' || key == 'Q')
            break;

        if (key == '1')
            target_mode = 0;
        else if (key == '2')
            target_mode = 3;
        else if (key == '3')
            target_mode = 4;
        else if (key == '4')
            target_mode = 5;
        else if (key == '5')
            target_mode = 6;
        else if (key == 'm' || key == 'M')
            show_edge = show_edge ? 0 : 1;
        else if (key == 'r' || key == 'R')
        {
            if (!recording)
            {
                writer.open("polygon_camera_output.avi", VideoWriter::fourcc('M', 'J', 'P', 'G'), real_fps, Size(frame.cols, frame.rows));
                if (writer.isOpened())
                {
                    recording = true;
                    cout << "녹화 시작: polygon_camera_output.avi" << endl;
                }
                else
                {
                    cerr << "녹화 파일을 열 수 없습니다." << endl;
                }
            }
            else
            {
                recording = false;
                writer.release();
                cout << "녹화 중지" << endl;
            }
        }
    }

    cap.release();
    if (writer.isOpened())
        writer.release();
    destroyAllWindows();
    return 0;
}


// 이 코드는 카메라 영상에서 객체의 외곽선을 찾고, approxPolyDP로 폴리곤을 만들어 특정 객체를 확인하는 예제입니다.

// 쉽게 설명 원리 : 카메라에서 영상을 입력받아, 그레이스케일로 변환 후 블러를 적용하여 노이즈를 줄입니다. 이후 Canny edge 검출을 통해 영상에서 경계선을 찾습니다. 
//findContours 함수를 사용하여 검출된 경계선에서 외곽선을 추출하고, approxPolyDP 함수를 이용해 외곽선을 다각형으로 단순화합니다. 마지막으로 꼭짓점의 개수, 면적, 원형도를 기준으로 
//특정 객체를 식별하여 화면에 표시합니다. 사용자는 키보드 입력을 통해 표시할 객체의 유형을 선택하거나, Edge 창을 켜고 끌 수 있으며, 녹화를 시작하거나 중지할 수 있습니다. 