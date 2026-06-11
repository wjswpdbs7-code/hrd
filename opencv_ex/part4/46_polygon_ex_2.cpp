#include <algorithm>
#include <cmath>
#include <iostream>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

using namespace std;
using namespace cv;

// 요구사항 처리 흐름
// → HSV 변환
// → 노란색 테이프 threshold
// → morphology로 노이즈 제거
// → 테이프 contour 검출
// → approxPolyDP로 테이프 4점 검출
// → 노란색 테이프 기준 homography 생성
// → 종이 영역 threshold
// → 종이 contour / polygon 검출
// → 종이 contour를 homography로 변환
// → contourArea로 비율 넓이 계산
// → 비정형 노트/종이의 넓이를 카메라로 계산
// → 관련 정보는 화면에 putText로 출력

// APC890W 웹캠 기준 기본 설정
const int cam_w = 640;
const int cam_h = 480;
const int target_fps = 30;

// 노란색 테이프 HSV 기본값
// OpenCV Hue 범위는 0~179입니다.
int yellow_low_h = 18;
int yellow_high_h = 38;
int yellow_low_s = 70;
int yellow_low_v = 80;

// 종이/노트 영역 기본값: 보통 흰색/밝은 종이는 채도가 낮고 밝기가 높습니다.
int paper_max_s = 90;
int paper_min_v = 110;

// 노이즈/면적/폴리곤 조절값
int morph_size = 2;
int min_tape_area = 700;
int min_paper_area = 2500;
int approx_percent = 2; // arcLength * approx_percent / 100.0

// 기준 테이프의 실제 크기(mm). 모르면 비율만 신뢰하면 됩니다.
// 예: 가로 100mm, 세로 30mm인 노란색 기준 테이프/스티커를 붙여두면 실제 넓이를 cm^2로 추정 가능.
int tape_width_mm = 100;
int tape_height_mm = 30;

int show_mask = 1;
int mirror_mode = 1;

static void on_trackbar(int, void *) {}

static void create_trackbar_safe(const string &name, const string &window, int &value, int max_value)
{
    // OpenCV 4.5+에서는 value 포인터를 넘기는 방식이 deprecated 경고를 냅니다.
    // nullptr로 생성하고 set/getTrackbarPos를 사용하는 방식이 안전합니다.
    createTrackbar(name, window, nullptr, max_value, on_trackbar);
    setTrackbarPos(name, window, value);
}

static void create_control_window()
{
    namedWindow("Controls", WINDOW_NORMAL);

    create_trackbar_safe("Yellow H low", "Controls", yellow_low_h, 179);
    create_trackbar_safe("Yellow H high", "Controls", yellow_high_h, 179);
    create_trackbar_safe("Yellow vivid", "Controls", yellow_low_s, 255);
    create_trackbar_safe("Yellow bright", "Controls", yellow_low_v, 255);

    create_trackbar_safe("Paper max color", "Controls", paper_max_s, 255);
    create_trackbar_safe("Paper min bright", "Controls", paper_min_v, 255);

    create_trackbar_safe("Noise clean", "Controls", morph_size, 15);
    create_trackbar_safe("Min tape area", "Controls", min_tape_area, 30000);
    create_trackbar_safe("Min paper area", "Controls", min_paper_area, 100000);
    create_trackbar_safe("Polygon detail", "Controls", approx_percent, 10);

    create_trackbar_safe("Tape width mm", "Controls", tape_width_mm, 500);
    create_trackbar_safe("Tape height mm", "Controls", tape_height_mm, 500);

    create_trackbar_safe("Show mask", "Controls", show_mask, 1);
    create_trackbar_safe("Mirror", "Controls", mirror_mode, 1);
}

static void read_control_values()
{
    yellow_low_h = getTrackbarPos("Yellow H low", "Controls");
    yellow_high_h = getTrackbarPos("Yellow H high", "Controls");
    yellow_low_s = getTrackbarPos("Yellow vivid", "Controls");
    yellow_low_v = getTrackbarPos("Yellow bright", "Controls");

    paper_max_s = getTrackbarPos("Paper max color", "Controls");
    paper_min_v = getTrackbarPos("Paper min bright", "Controls");

    morph_size = getTrackbarPos("Noise clean", "Controls");
    min_tape_area = getTrackbarPos("Min tape area", "Controls");
    min_paper_area = getTrackbarPos("Min paper area", "Controls");
    approx_percent = getTrackbarPos("Polygon detail", "Controls");

    tape_width_mm = getTrackbarPos("Tape width mm", "Controls");
    tape_height_mm = getTrackbarPos("Tape height mm", "Controls");

    show_mask = getTrackbarPos("Show mask", "Controls");
    mirror_mode = getTrackbarPos("Mirror", "Controls");
}

static void normalize_values()
{
    if (yellow_low_h > yellow_high_h)
        swap(yellow_low_h, yellow_high_h);

    yellow_low_s = min(max(yellow_low_s, 0), 255);
    yellow_low_v = min(max(yellow_low_v, 0), 255);
    paper_max_s = min(max(paper_max_s, 0), 255);
    paper_min_v = min(max(paper_min_v, 0), 255);
    morph_size = max(0, morph_size);
    min_tape_area = max(0, min_tape_area);
    min_paper_area = max(0, min_paper_area);
    approx_percent = max(1, approx_percent);
    tape_width_mm = max(1, tape_width_mm);
    tape_height_mm = max(1, tape_height_mm);
}

static void draw_text(Mat &img, const string &text, Point pos, Scalar color = Scalar(255, 255, 255), double scale = 0.55)
{
    putText(img, text, pos, FONT_HERSHEY_SIMPLEX, scale, Scalar(0, 0, 0), 3, LINE_AA);
    putText(img, text, pos, FONT_HERSHEY_SIMPLEX, scale, color, 1, LINE_AA);
}

static vector<Point2f> order_points(const vector<Point> &pts)
{
    vector<Point2f> p;
    for (const Point &pt : pts)
        p.emplace_back(static_cast<float>(pt.x), static_cast<float>(pt.y));

    vector<Point2f> ordered(4);

    // 좌상: x+y 최소, 우하: x+y 최대
    // 우상: x-y 최대, 좌하: x-y 최소
    ordered[0] = *min_element(p.begin(), p.end(), [](const Point2f &a, const Point2f &b) {
        return a.x + a.y < b.x + b.y;
    });
    ordered[2] = *max_element(p.begin(), p.end(), [](const Point2f &a, const Point2f &b) {
        return a.x + a.y < b.x + b.y;
    });
    ordered[1] = *max_element(p.begin(), p.end(), [](const Point2f &a, const Point2f &b) {
        return a.x - a.y < b.x - b.y;
    });
    ordered[3] = *min_element(p.begin(), p.end(), [](const Point2f &a, const Point2f &b) {
        return a.x - a.y < b.x - b.y;
    });

    return ordered;
}

static vector<Point> rect_to_points(const RotatedRect &rr)
{
    Point2f vertices[4];
    rr.points(vertices);
    vector<Point> pts;
    for (int i = 0; i < 4; ++i)
        pts.emplace_back(cvRound(vertices[i].x), cvRound(vertices[i].y));
    return pts;
}

static vector<Point> to_int_points(const vector<Point2f> &pts)
{
    vector<Point> result;
    result.reserve(pts.size());
    for (const Point2f &p : pts)
        result.emplace_back(cvRound(p.x), cvRound(p.y));
    return result;
}

static bool find_tape_quad(const Mat &yellow_mask, vector<Point> &tape_quad, double &tape_area)
{
    vector<vector<Point>> contours;
    findContours(yellow_mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    double best_area = 0.0;
    vector<Point> best_contour;

    for (const vector<Point> &contour : contours)
    {
        double area = contourArea(contour);
        if (area < min_tape_area)
            continue;

        if (area > best_area)
        {
            best_area = area;
            best_contour = contour;
        }
    }

    if (best_contour.empty())
        return false;

    vector<Point> approx;
    double peri = arcLength(best_contour, true);
    approxPolyDP(best_contour, approx, peri * (approx_percent / 100.0), true);

    if (approx.size() == 4)
    {
        tape_quad = approx;
    }
    else
    {
        // approxPolyDP가 정확히 4점을 못 잡아도 homography가 가능하도록 minAreaRect로 보정합니다.
        tape_quad = rect_to_points(minAreaRect(best_contour));
    }

    tape_area = best_area;
    return tape_quad.size() == 4;
}

static bool find_paper_contour(const Mat &paper_mask, vector<Point> &paper_contour, vector<Point> &paper_polygon, double &paper_area)
{
    vector<vector<Point>> contours;
    findContours(paper_mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    double best_area = 0.0;
    vector<Point> best_contour;

    for (const vector<Point> &contour : contours)
    {
        double area = contourArea(contour);
        if (area < min_paper_area)
            continue;

        Rect box = boundingRect(contour);
        // 화면 전체 배경이 잡히는 경우를 줄이기 위한 완화 필터
        if (box.width > paper_mask.cols * 0.97 && box.height > paper_mask.rows * 0.97)
            continue;

        if (area > best_area)
        {
            best_area = area;
            best_contour = contour;
        }
    }

    if (best_contour.empty())
        return false;

    double peri = arcLength(best_contour, true);
    approxPolyDP(best_contour, paper_polygon, peri * (approx_percent / 100.0), true);

    paper_contour = best_contour;
    paper_area = best_area;
    return true;
}

static void draw_polygon(Mat &img, const vector<Point> &pts, Scalar color, int thickness = 3)
{
    if (pts.empty())
        return;
    vector<vector<Point>> poly = {pts};
    drawContours(img, poly, 0, color, thickness, LINE_AA);
    for (const Point &p : pts)
        circle(img, p, 4, Scalar(0, 0, 255), FILLED, LINE_AA);
}

static string format_double(double value, int precision = 2)
{
    char buf[128];
    snprintf(buf, sizeof(buf), "%.*f", precision, value);
    return string(buf);
}

int main()
{
    VideoCapture cap(0, CAP_V4L2);
    if (!cap.isOpened())
    {
        cerr << "카메라 열기 실패!" << endl;
        return -1;
    }

    cap.set(CAP_PROP_FOURCC, VideoWriter::fourcc('M', 'J', 'P', 'G'));
    cap.set(CAP_PROP_FRAME_WIDTH, cam_w);
    cap.set(CAP_PROP_FRAME_HEIGHT, cam_h);
    cap.set(CAP_PROP_FPS, target_fps);
    cap.set(CAP_PROP_BUFFERSIZE, 1);

    int real_w = static_cast<int>(cap.get(CAP_PROP_FRAME_WIDTH));
    int real_h = static_cast<int>(cap.get(CAP_PROP_FRAME_HEIGHT));
    int real_fourcc = static_cast<int>(cap.get(CAP_PROP_FOURCC));

    cout << "비정형 노트/종이 넓이 계산 예제" << endl;
    cout << "카메라: " << real_w << "x" << real_h << " FOURCC="
         << char(real_fourcc & 255)
         << char((real_fourcc >> 8) & 255)
         << char((real_fourcc >> 16) & 255)
         << char((real_fourcc >> 24) & 255) << endl;
    cout << "ESC/q: 종료, m: mask 창 on/off" << endl;
    cout << "노란색 테이프 실제 크기를 Controls의 Tape width/height mm에 맞추면 cm^2 추정값이 계산됩니다." << endl;

    create_control_window();
    namedWindow("Camera Area", WINDOW_NORMAL);
    namedWindow("Masks", WINDOW_NORMAL);
    namedWindow("Top View", WINDOW_NORMAL);

    Mat frame, hsv, yellow_mask, paper_mask, combined_mask;
    Mat kernel;
    int last_morph_size = -1;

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

        read_control_values();
        normalize_values();

        cvtColor(frame, hsv, COLOR_BGR2HSV);

        // 1. 노란색 테이프 threshold
        inRange(hsv,
                Scalar(yellow_low_h, yellow_low_s, yellow_low_v),
                Scalar(yellow_high_h, 255, 255),
                yellow_mask);

        // 2. 종이 영역 threshold: 낮은 채도 + 높은 밝기
        inRange(hsv,
                Scalar(0, 0, paper_min_v),
                Scalar(179, paper_max_s, 255),
                paper_mask);

        // 노란색 테이프는 종이 mask에서 제외
        paper_mask.setTo(0, yellow_mask);

        // 3. morphology로 노이즈 제거
        if (morph_size > 0)
        {
            if (morph_size != last_morph_size)
            {
                int ksize = morph_size * 2 + 1;
                kernel = getStructuringElement(MORPH_ELLIPSE, Size(ksize, ksize));
                last_morph_size = morph_size;
            }
            morphologyEx(yellow_mask, yellow_mask, MORPH_OPEN, kernel);
            morphologyEx(yellow_mask, yellow_mask, MORPH_CLOSE, kernel);
            morphologyEx(paper_mask, paper_mask, MORPH_OPEN, kernel);
            morphologyEx(paper_mask, paper_mask, MORPH_CLOSE, kernel);
        }

        // 4. 테이프 contour / polygon 검출
        vector<Point> tape_quad;
        double tape_area_px = 0.0;
        bool tape_ok = find_tape_quad(yellow_mask, tape_quad, tape_area_px);

        // 5. 종이 contour / polygon 검출
        vector<Point> paper_contour, paper_polygon;
        double paper_area_px = 0.0;
        bool paper_ok = find_paper_contour(paper_mask, paper_contour, paper_polygon, paper_area_px);

        Mat top_view = Mat::zeros(Size(720, 520), CV_8UC3);
        top_view.setTo(Scalar(35, 35, 35));

        double ref_area_px = 0.0;
        double paper_area_ref = 0.0;
        double area_ratio = 0.0;
        double estimated_cm2 = 0.0;
        bool homography_ok = false;

        if (tape_ok)
        {
            draw_polygon(frame, tape_quad, Scalar(0, 255, 255), 3);
            Rect tbox = boundingRect(tape_quad);
            draw_text(frame, "YELLOW TAPE", Point(tbox.x, max(25, tbox.y - 8)), Scalar(0, 255, 255));

            // 노란색 테이프 기준 homography 생성
            vector<Point2f> src = order_points(tape_quad);

            // top view에서 기준 테이프를 보기 좋게 배치합니다.
            // 실제 가로/세로 비율을 반영합니다.
            int dst_w = 320;
            int dst_h = max(30, static_cast<int>(dst_w * (static_cast<double>(tape_height_mm) / tape_width_mm)));
            dst_h = min(dst_h, 220);

            vector<Point2f> dst = {
                Point2f(200, 180),
                Point2f(200 + dst_w, 180),
                Point2f(200 + dst_w, 180 + dst_h),
                Point2f(200, 180 + dst_h)};

            Mat H = getPerspectiveTransform(src, dst);
            homography_ok = !H.empty();
            vector<Point> dst_i = to_int_points(dst);
            ref_area_px = contourArea(dst_i);

            if (homography_ok)
            {
                polylines(top_view, dst_i, true, Scalar(0, 255, 255), 3, LINE_AA);
                draw_text(top_view, "Reference yellow tape", Point(200, 165), Scalar(0, 255, 255));

                if (paper_ok)
                {
                    draw_polygon(frame, paper_polygon, Scalar(0, 255, 0), 3);
                    Rect pbox = boundingRect(paper_polygon);
                    draw_text(frame, "PAPER / NOTE", Point(pbox.x, max(25, pbox.y - 8)), Scalar(0, 255, 0));

                    // 종이 contour를 homography로 변환
                    vector<Point2f> paper_contour_f;
                    paper_contour_f.reserve(paper_contour.size());
                    for (const Point &p : paper_contour)
                        paper_contour_f.emplace_back(static_cast<float>(p.x), static_cast<float>(p.y));

                    vector<Point2f> paper_warp_f;
                    perspectiveTransform(paper_contour_f, paper_warp_f, H);

                    vector<Point> paper_warp;
                    paper_warp.reserve(paper_warp_f.size());
                    for (const Point2f &p : paper_warp_f)
                        paper_warp.emplace_back(cvRound(p.x), cvRound(p.y));

                    paper_area_ref = fabs(contourArea(paper_warp));
                    area_ratio = ref_area_px > 0.0 ? paper_area_ref / ref_area_px : 0.0;

                    // 실제 테이프 면적(cm^2)을 이용한 종이 넓이 추정
                    double tape_area_cm2 = (tape_width_mm / 10.0) * (tape_height_mm / 10.0);
                    estimated_cm2 = area_ratio * tape_area_cm2;

                    draw_polygon(top_view, paper_warp, Scalar(0, 255, 0), 2);
                    draw_text(top_view, "Transformed paper contour", Point(20, 40), Scalar(0, 255, 0));
                }
            }
        }

        ++frame_count;
        if (frame_count % 10 == 0)
        {
            tm.stop();
            display_fps = 10.0 / tm.getTimeSec();
            tm.reset();
            tm.start();
        }

        // 화면 정보 출력
        draw_text(frame, "HSV -> yellow tape -> homography -> paper area", Point(15, 28), Scalar(255, 255, 255));
        draw_text(frame, "FPS: " + format_double(display_fps, 1) +
                             " | Tape: " + string(tape_ok ? "OK" : "NOT FOUND") +
                             " | Paper: " + string(paper_ok ? "OK" : "NOT FOUND"),
                  Point(15, 55), tape_ok && paper_ok ? Scalar(0, 255, 0) : Scalar(0, 0, 255));
        draw_text(frame, "Tape area px: " + format_double(tape_area_px, 0) +
                             " | Paper area px: " + format_double(paper_area_px, 0) +
                             " | Homography: " + string(homography_ok ? "OK" : "NO"),
                  Point(15, 82), Scalar(255, 255, 255));
        draw_text(frame, "Ratio paper/tape: " + format_double(area_ratio, 3) +
                             " | Estimated area: " + format_double(estimated_cm2, 2) + " cm^2",
                  Point(15, frame.rows - 45), Scalar(0, 255, 255));
        draw_text(frame, "Tape real size: " + to_string(tape_width_mm) + "mm x " + to_string(tape_height_mm) +
                             "mm | approx " + to_string(approx_percent) + "%",
                  Point(15, frame.rows - 18), Scalar(255, 255, 255));

        draw_text(top_view, "Top View / Homography Result", Point(20, 25), Scalar(255, 255, 255));
        draw_text(top_view, "paper/tape ratio: " + format_double(area_ratio, 3), Point(20, 470), Scalar(0, 255, 255));
        draw_text(top_view, "estimated: " + format_double(estimated_cm2, 2) + " cm^2", Point(20, 500), Scalar(0, 255, 255));

        imshow("Camera Area", frame);
        imshow("Top View", top_view);

        if (show_mask)
        {
            Mat yellow_bgr, paper_bgr;
            cvtColor(yellow_mask, yellow_bgr, COLOR_GRAY2BGR);
            cvtColor(paper_mask, paper_bgr, COLOR_GRAY2BGR);
            yellow_bgr.setTo(Scalar(0, 255, 255), yellow_mask);
            paper_bgr.setTo(Scalar(0, 255, 0), paper_mask);
            addWeighted(yellow_bgr, 0.7, paper_bgr, 0.7, 0, combined_mask);
            draw_text(combined_mask, "Yellow mask + Paper mask", Point(15, 25), Scalar(255, 255, 255));
            imshow("Masks", combined_mask);
        }

        int key = waitKey(1);
        if (key == 27 || key == 'q' || key == 'Q')
            break;
        if (key == 'm' || key == 'M')
            show_mask = show_mask ? 0 : 1;
    }

    cap.release();
    destroyAllWindows();
    return 0;
}
