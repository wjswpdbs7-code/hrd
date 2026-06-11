#include <algorithm>
#include <deque>
#include <iostream>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

using namespace std;
using namespace cv;

// APC890W / USB 웹캠 최적화 버전
// 기능
// 1. 실제 카메라에서 RED / BLUE / GREEN 색상만 엄격하게 감지
// 2. 사각형 박스 대신 객체의 외곽선(contour edge)을 표시
// 3. 감지 테스트용 가상 화면 추가: 여러 색/모양/크기의 도형이 움직이고 사라졌다 나타남
// 4. 최근 감지 데이터를 Data Log 창에 누적 표시
// 5. 비전문가도 이해하기 쉬운 조절바 이름 사용

struct ColorRange
{
    string name;
    Scalar draw_color; // BGR
    vector<pair<int, int>> hue_ranges;
};

struct DetectionInfo
{
    string source;
    string color;
    int confidence;
    int area;
    int pixels;
    Point center;
    int frame_no;
};

struct TestShape
{
    string color_name;
    Scalar color;
    int shape_type; // 0 circle, 1 rectangle, 2 triangle, 3 ellipse
    Point2f start;
    Point2f velocity;
    int size;
    int cycle;
    int visible_start;
    int visible_end;
};

// OpenCV HSV Hue 범위: 0 ~ 179
// 빨강은 0 근처와 179 근처에 걸쳐 있으므로 2개 구간으로 처리합니다.
const vector<ColorRange> COLOR_RANGES = {
    {"RED", Scalar(0, 0, 255), {{0, 10}, {170, 179}}},
    {"BLUE", Scalar(255, 0, 0), {{95, 130}}},
    {"GREEN", Scalar(0, 255, 0), {{40, 85}}},
};

const vector<TestShape> TEST_SHAPES = {
    {"RED", Scalar(0, 0, 255), 0, Point2f(70, 80), Point2f(2.3f, 1.2f), 32, 210, 0, 150},
    {"BLUE", Scalar(255, 0, 0), 1, Point2f(540, 90), Point2f(-2.1f, 1.5f), 58, 180, 20, 165},
    {"GREEN", Scalar(0, 255, 0), 2, Point2f(120, 360), Point2f(2.0f, -1.1f), 70, 240, 30, 210},
    {"RED", Scalar(0, 0, 230), 3, Point2f(530, 350), Point2f(-1.8f, -1.4f), 48, 160, 0, 115},
    {"BLUE", Scalar(220, 0, 0), 0, Point2f(310, 240), Point2f(1.4f, 2.0f), 24, 130, 35, 125},
    {"GREEN", Scalar(0, 210, 0), 1, Point2f(250, 70), Point2f(1.7f, 1.6f), 42, 190, 50, 175},
};

// 비전문가용 조절값
int color_strength = 100;  // 채도 기준. 높을수록 선명한 색만 감지
int brightness_need = 80;  // 밝기 기준. 높을수록 어두운 물체 제외
int noise_cleanup = 1;     // 노이즈 제거 강도
int small_ignore = 500;    // 너무 작은 객체 무시 기준
int color_pixel_need = 300; // 객체 안에서 필요한 색 픽셀 수
int sure_percent = 35;     // 해당 색이라고 확신하는 비율
int speed_mode = 2;        // 1 정확, 2 기본, 3 빠름, 4 매우 빠름
int show_mask = 1;
int mirror_mode = 1;
int show_test_screen = 1;

static void on_trackbar(int, void *) {}

static void create_control_window()
{
    namedWindow("Easy Controls", WINDOW_NORMAL);

    // OpenCV 트랙바 이름은 짧을수록 보기 좋아서 쉬운 영어로 표기했습니다.
    createTrackbar("Color vivid", "Easy Controls", &color_strength, 255, on_trackbar);
    createTrackbar("Bright enough", "Easy Controls", &brightness_need, 255, on_trackbar);
    createTrackbar("Noise clean", "Easy Controls", &noise_cleanup, 10, on_trackbar);
    createTrackbar("Ignore small", "Easy Controls", &small_ignore, 20000, on_trackbar);
    createTrackbar("Color pixels", "Easy Controls", &color_pixel_need, 200000, on_trackbar);
    createTrackbar("Sure percent", "Easy Controls", &sure_percent, 100, on_trackbar);
    createTrackbar("Speed 1good 4fast", "Easy Controls", &speed_mode, 4, on_trackbar);
    createTrackbar("Show mask", "Easy Controls", &show_mask, 1, on_trackbar);
    createTrackbar("Mirror cam", "Easy Controls", &mirror_mode, 1, on_trackbar);
    createTrackbar("Test screen", "Easy Controls", &show_test_screen, 1, on_trackbar);
}

static void normalize_values()
{
    color_strength = min(max(color_strength, 0), 255);
    brightness_need = min(max(brightness_need, 0), 255);
    noise_cleanup = max(noise_cleanup, 0);
    small_ignore = max(small_ignore, 0);
    color_pixel_need = max(color_pixel_need, 0);
    sure_percent = min(max(sure_percent, 0), 100);

    if (speed_mode < 1)
        speed_mode = 1;
    if (speed_mode > 4)
        speed_mode = 4;
}

static void draw_text(Mat &frame, const string &text, Point pos, Scalar color = Scalar(255, 255, 255), double scale = 0.55)
{
    putText(frame, text, pos, FONT_HERSHEY_SIMPLEX, scale, Scalar(0, 0, 0), 3, LINE_AA);
    putText(frame, text, pos, FONT_HERSHEY_SIMPLEX, scale, color, 1, LINE_AA);
}

static void draw_label(Mat &frame, const string &text, Point pos, Scalar color)
{
    int baseline = 0;
    Size text_size = getTextSize(text, FONT_HERSHEY_SIMPLEX, 0.48, 1, &baseline);

    Rect bg(pos.x, pos.y - text_size.height - 8, text_size.width + 10, text_size.height + baseline + 10);
    bg &= Rect(0, 0, frame.cols, frame.rows);

    if (bg.width > 0 && bg.height > 0)
    {
        rectangle(frame, bg, Scalar(0, 0, 0), FILLED);
        rectangle(frame, bg, color, 1);
    }

    draw_text(frame, text, Point(pos.x + 5, pos.y - 5), color, 0.48);
}

static void build_color_mask(const Mat &hsv, const ColorRange &range, Mat &mask, Mat &tmp)
{
    mask = Mat::zeros(hsv.size(), CV_8UC1);

    for (const auto &h_range : range.hue_ranges)
    {
        inRange(hsv,
                Scalar(h_range.first, color_strength, brightness_need),
                Scalar(h_range.second, 255, 255),
                tmp);
        bitwise_or(mask, tmp, mask);
    }
}

static double contour_confidence_percent(const Mat &mask, const vector<Point> &contour)
{
    Rect box = boundingRect(contour) & Rect(0, 0, mask.cols, mask.rows);
    if (box.empty())
        return 0.0;

    const int mask_pixels = countNonZero(mask(box));
    const int box_pixels = box.width * box.height;
    if (box_pixels <= 0)
        return 0.0;

    return 100.0 * static_cast<double>(mask_pixels) / static_cast<double>(box_pixels);
}

static Point2f bounce_position(Point2f start, Point2f velocity, int frame_no, Size canvas_size, int margin)
{
    auto bounce = [](float value, float max_value) {
        if (max_value <= 0.0f)
            return 0.0f;
        float period = max_value * 2.0f;
        float x = fmod(value, period);
        if (x < 0)
            x += period;
        if (x > max_value)
            x = period - x;
        return x;
    };

    float max_x = static_cast<float>(max(1, canvas_size.width - margin * 2));
    float max_y = static_cast<float>(max(1, canvas_size.height - margin * 2));

    return Point2f(bounce(start.x + velocity.x * frame_no, max_x) + margin,
                   bounce(start.y + velocity.y * frame_no, max_y) + margin);
}

static void draw_test_scene(Mat &test_frame, int frame_no)
{
    test_frame = Mat(Size(640, 480), CV_8UC3, Scalar(35, 35, 35));

    // 감지하면 안 되는 애매한 색/무채색 배경 도형도 일부 배치합니다.
    // color_strength와 sure_percent가 낮으면 이 도형들이 잘못 잡힐 수 있습니다.
    circle(test_frame, Point(570, 420), 35, Scalar(80, 80, 80), FILLED);
    rectangle(test_frame, Rect(20, 400, 80, 45), Scalar(90, 90, 120), FILLED);
    ellipse(test_frame, Point(520, 45), Size(55, 25), 0, 0, 360, Scalar(40, 80, 80), FILLED);

    for (const TestShape &shape : TEST_SHAPES)
    {
        int phase = frame_no % shape.cycle;
        bool visible = phase >= shape.visible_start && phase <= shape.visible_end;
        if (!visible)
            continue;

        Point2f pos = bounce_position(shape.start, shape.velocity, frame_no, test_frame.size(), shape.size + 15);
        Point center(cvRound(pos.x), cvRound(pos.y));

        if (shape.shape_type == 0)
        {
            circle(test_frame, center, shape.size, shape.color, FILLED, LINE_AA);
        }
        else if (shape.shape_type == 1)
        {
            Rect r(center.x - shape.size, center.y - shape.size / 2, shape.size * 2, shape.size);
            r &= Rect(0, 0, test_frame.cols, test_frame.rows);
            rectangle(test_frame, r, shape.color, FILLED, LINE_AA);
        }
        else if (shape.shape_type == 2)
        {
            vector<Point> pts = {
                Point(center.x, center.y - shape.size),
                Point(center.x - shape.size, center.y + shape.size),
                Point(center.x + shape.size, center.y + shape.size)};
            fillConvexPoly(test_frame, pts, shape.color, LINE_AA);
        }
        else
        {
            ellipse(test_frame, center, Size(shape.size + 18, shape.size), frame_no % 180, 0, 360, shape.color, FILLED, LINE_AA);
        }
    }

    draw_text(test_frame, "TEST SCREEN: moving shapes appear/disappear", Point(15, 28), Scalar(255, 255, 255));
    draw_text(test_frame, "Only clear RED / BLUE / GREEN should be detected", Point(15, 52), Scalar(255, 255, 255), 0.5);
}

static vector<DetectionInfo> detect_and_draw(Mat &frame,
                                             const string &source_name,
                                             int frame_no,
                                             Mat &combined_mask,
                                             int &last_morph_size,
                                             Mat &kernel)
{
    vector<DetectionInfo> detections;

    Mat small, hsv, mask, tmp;
    const int divisor = max(1, speed_mode);
    if (divisor == 1)
        small = frame;
    else
        resize(frame, small, Size(frame.cols / divisor, frame.rows / divisor), 0, 0, INTER_AREA);

    cvtColor(small, hsv, COLOR_BGR2HSV);
    combined_mask = Mat::zeros(hsv.size(), CV_8UC1);

    const double scale_x = static_cast<double>(frame.cols) / hsv.cols;
    const double scale_y = static_cast<double>(frame.rows) / hsv.rows;
    const double scale_area = scale_x * scale_y;

    for (const ColorRange &color_range : COLOR_RANGES)
    {
        build_color_mask(hsv, color_range, mask, tmp);

        if (noise_cleanup > 0)
        {
            if (noise_cleanup != last_morph_size)
            {
                const int kernel_size = noise_cleanup * 2 + 1;
                kernel = getStructuringElement(MORPH_ELLIPSE, Size(kernel_size, kernel_size));
                last_morph_size = noise_cleanup;
            }
            morphologyEx(mask, mask, MORPH_OPEN, kernel);
            morphologyEx(mask, mask, MORPH_CLOSE, kernel);
        }

        bitwise_or(combined_mask, mask, combined_mask);

        vector<vector<Point>> contours;
        findContours(mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

        for (const vector<Point> &contour : contours)
        {
            const double area_small = contourArea(contour);
            const double area_original = area_small * scale_area;
            if (area_original < small_ignore)
                continue;

            const double confidence = contour_confidence_percent(mask, contour);
            if (confidence < sure_percent)
                continue;

            Mat single_contour_mask = Mat::zeros(mask.size(), CV_8UC1);
            vector<vector<Point>> one_contour = {contour};
            drawContours(single_contour_mask, one_contour, 0, Scalar(255), FILLED);
            const int object_mask_pixels_original = static_cast<int>(countNonZero(single_contour_mask & mask) * scale_area);
            if (object_mask_pixels_original < color_pixel_need)
                continue;

            vector<Point> scaled_contour;
            scaled_contour.reserve(contour.size());
            for (const Point &p : contour)
            {
                scaled_contour.emplace_back(static_cast<int>(p.x * scale_x), static_cast<int>(p.y * scale_y));
            }

            vector<vector<Point>> scaled_contours = {scaled_contour};
            drawContours(frame, scaled_contours, 0, color_range.draw_color, 3, LINE_AA);

            Moments m = moments(contour);
            Point center(0, 0);
            if (m.m00 != 0)
            {
                center.x = static_cast<int>((m.m10 / m.m00) * scale_x);
                center.y = static_cast<int>((m.m01 / m.m00) * scale_y);
                circle(frame, center, 3, color_range.draw_color, FILLED);
            }

            Rect box = boundingRect(scaled_contour) & Rect(0, 0, frame.cols, frame.rows);
            string label = color_range.name +
                           " sure:" + to_string(static_cast<int>(confidence)) + "%" +
                           " size:" + to_string(static_cast<int>(area_original)) +
                           " px:" + to_string(object_mask_pixels_original);
            draw_label(frame, label, Point(box.x, max(25, box.y)), color_range.draw_color);

            detections.push_back({source_name,
                                  color_range.name,
                                  static_cast<int>(confidence),
                                  static_cast<int>(area_original),
                                  object_mask_pixels_original,
                                  center,
                                  frame_no});
        }
    }

    return detections;
}

static void push_history(deque<DetectionInfo> &history, const vector<DetectionInfo> &detections)
{
    for (const DetectionInfo &d : detections)
    {
        history.push_front(d);
        while (history.size() > 80)
            history.pop_back();
    }
}

static Mat make_data_log_window(const deque<DetectionInfo> &history, double fps, int cam_count, int test_count)
{
    Mat log_img(Size(720, 520), CV_8UC3, Scalar(25, 25, 25));

    int red_count = 0, blue_count = 0, green_count = 0;
    int red_sum = 0, blue_sum = 0, green_sum = 0;

    for (const DetectionInfo &d : history)
    {
        if (d.color == "RED")
        {
            ++red_count;
            red_sum += d.confidence;
        }
        else if (d.color == "BLUE")
        {
            ++blue_count;
            blue_sum += d.confidence;
        }
        else if (d.color == "GREEN")
        {
            ++green_count;
            green_sum += d.confidence;
        }
    }

    draw_text(log_img, "DATA LOG - recent detections are stored here", Point(18, 30), Scalar(255, 255, 255), 0.65);
    draw_text(log_img, "FPS " + to_string(fps).substr(0, 5) +
                       " | Camera objects " + to_string(cam_count) +
                       " | Test objects " + to_string(test_count),
              Point(18, 62), Scalar(0, 255, 0), 0.55);

    draw_text(log_img, "Easy control meaning", Point(18, 100), Scalar(255, 255, 0), 0.55);
    draw_text(log_img, "Color vivid: higher = only strong clear color", Point(18, 126), Scalar(220, 220, 220), 0.48);
    draw_text(log_img, "Bright enough: higher = ignore dark area", Point(18, 148), Scalar(220, 220, 220), 0.48);
    draw_text(log_img, "Sure percent: higher = must be more clearly that color", Point(18, 170), Scalar(220, 220, 220), 0.48);
    draw_text(log_img, "Speed 1good 4fast: 1 accurate / 4 fast", Point(18, 192), Scalar(220, 220, 220), 0.48);

    draw_text(log_img, "Recent 80 summary", Point(390, 100), Scalar(255, 255, 0), 0.55);
    draw_text(log_img, "RED   count " + to_string(red_count) + " avg sure " + to_string(red_count ? red_sum / red_count : 0) + "%",
              Point(390, 130), Scalar(0, 0, 255), 0.52);
    draw_text(log_img, "BLUE  count " + to_string(blue_count) + " avg sure " + to_string(blue_count ? blue_sum / blue_count : 0) + "%",
              Point(390, 158), Scalar(255, 0, 0), 0.52);
    draw_text(log_img, "GREEN count " + to_string(green_count) + " avg sure " + to_string(green_count ? green_sum / green_count : 0) + "%",
              Point(390, 186), Scalar(0, 255, 0), 0.52);

    line(log_img, Point(15, 215), Point(705, 215), Scalar(90, 90, 90), 1);
    draw_text(log_img, "Recent detections", Point(18, 242), Scalar(255, 255, 0), 0.55);

    int y = 270;
    int shown = 0;
    for (const DetectionInfo &d : history)
    {
        if (shown >= 12)
            break;

        Scalar color = Scalar(255, 255, 255);
        if (d.color == "RED")
            color = Scalar(0, 0, 255);
        else if (d.color == "BLUE")
            color = Scalar(255, 0, 0);
        else if (d.color == "GREEN")
            color = Scalar(0, 255, 0);

        string row = "#" + to_string(d.frame_no) + " " + d.source + " " + d.color +
                     " sure " + to_string(d.confidence) + "%" +
                     " size " + to_string(d.area) +
                     " px " + to_string(d.pixels) +
                     " center(" + to_string(d.center.x) + "," + to_string(d.center.y) + ")";
        draw_text(log_img, row, Point(18, y), color, 0.47);
        y += 20;
        ++shown;
    }

    if (history.empty())
        draw_text(log_img, "No clear red/blue/green object yet", Point(18, 270), Scalar(180, 180, 180), 0.5);

    return log_img;
}

int main()
{
    const int cam_index = 0;
    const int cam_w = 640;
    const int cam_h = 480;
    const int target_fps = 30;

    VideoCapture cap(cam_index, CAP_V4L2);
    if (!cap.isOpened())
    {
        cerr << "카메라 열기 실패! /dev/video0 또는 권한을 확인하세요." << endl;
        return -1;
    }

    // APC890W는 MJPG 640x480 30fps를 지원합니다.
    cap.set(CAP_PROP_FOURCC, VideoWriter::fourcc('M', 'J', 'P', 'G'));
    cap.set(CAP_PROP_FRAME_WIDTH, cam_w);
    cap.set(CAP_PROP_FRAME_HEIGHT, cam_h);
    cap.set(CAP_PROP_FPS, target_fps);
    cap.set(CAP_PROP_BUFFERSIZE, 1);

    const int real_w = static_cast<int>(cap.get(CAP_PROP_FRAME_WIDTH));
    const int real_h = static_cast<int>(cap.get(CAP_PROP_FRAME_HEIGHT));
    const double real_fps = cap.get(CAP_PROP_FPS) > 0 ? cap.get(CAP_PROP_FPS) : target_fps;
    const int real_fourcc = static_cast<int>(cap.get(CAP_PROP_FOURCC));

    cout << "카메라 설정" << endl;
    cout << "  Backend: CAP_V4L2" << endl;
    cout << "  Size   : " << real_w << "x" << real_h << endl;
    cout << "  FPS    : " << real_fps << endl;
    cout << "  FOURCC : " << char(real_fourcc & 255)
         << char((real_fourcc >> 8) & 255)
         << char((real_fourcc >> 16) & 255)
         << char((real_fourcc >> 24) & 255) << endl;
    cout << endl;
    cout << "감지 색상: RED, BLUE, GREEN" << endl;
    cout << "조작키" << endl;
    cout << "  ESC/q : 종료" << endl;
    cout << "  s     : 영상 저장 시작/중지" << endl;
    cout << "  m     : Mask 창 표시 on/off" << endl;
    cout << "  t     : 테스트 도형 화면 on/off" << endl;
    cout << "  1~4   : 처리 속도 변경. 2 또는 3 권장" << endl;
    cout << endl;

    create_control_window();
    namedWindow("Camera", WINDOW_NORMAL);
    namedWindow("Mask", WINDOW_NORMAL);
    namedWindow("Data Log", WINDOW_NORMAL);
    namedWindow("Test Shapes", WINDOW_NORMAL);

    Mat frame, test_frame, combined_mask_cam, combined_mask_test, mask_show, log_img;
    Mat kernel;
    int last_morph_size = -1;

    VideoWriter writer;
    bool is_recording = false;

    deque<DetectionInfo> history;

    TickMeter fps_timer;
    fps_timer.start();
    int frame_count = 0;
    double display_fps = 0.0;

    while (true)
    {
        if (!cap.read(frame) || frame.empty())
        {
            cerr << "빈 프레임이 입력되었습니다." << endl;
            break;
        }

        normalize_values();

        if (mirror_mode)
            flip(frame, frame, 1);

        vector<DetectionInfo> cam_detections = detect_and_draw(frame, "CAM", frame_count, combined_mask_cam, last_morph_size, kernel);
        push_history(history, cam_detections);

        vector<DetectionInfo> test_detections;
        if (show_test_screen)
        {
            draw_test_scene(test_frame, frame_count);
            test_detections = detect_and_draw(test_frame, "TEST", frame_count, combined_mask_test, last_morph_size, kernel);
            push_history(history, test_detections);
        }

        ++frame_count;
        if (frame_count % 10 == 0)
        {
            fps_timer.stop();
            display_fps = 10.0 / fps_timer.getTimeSec();
            fps_timer.reset();
            fps_timer.start();
        }

        draw_text(frame,
                  "FPS: " + to_string(display_fps).substr(0, 5) +
                      " | Speed: " + to_string(speed_mode) +
                      " | Camera detected: " + to_string(cam_detections.size()),
                  Point(15, frame.rows - 72), Scalar(0, 255, 0));
        draw_text(frame,
                  "Need clear color: vivid>=" + to_string(color_strength) +
                      " bright>=" + to_string(brightness_need) +
                      " sure>=" + to_string(sure_percent) + "%",
                  Point(15, frame.rows - 46), Scalar(255, 255, 255));
        draw_text(frame,
                  "RED / BLUE / GREEN only | Mask:" + string(show_mask ? "ON" : "OFF") +
                      " | Test:" + string(show_test_screen ? "ON" : "OFF") +
                      " | REC:" + string(is_recording ? "ON" : "OFF"),
                  Point(15, frame.rows - 20), Scalar(255, 255, 255));

        imshow("Camera", frame);

        if (show_test_screen)
        {
            draw_text(test_frame,
                      "Detected: " + to_string(test_detections.size()) +
                          " | Same detector as camera",
                      Point(15, test_frame.rows - 20), Scalar(255, 255, 255));
            imshow("Test Shapes", test_frame);
        }
        else
        {
            Mat off(Size(640, 120), CV_8UC3, Scalar(30, 30, 30));
            draw_text(off, "Test screen is OFF. Press 't' or set Test screen=1", Point(15, 65), Scalar(200, 200, 200));
            imshow("Test Shapes", off);
        }

        if (show_mask)
        {
            Mat combined_mask = combined_mask_cam;
            if (show_test_screen && !combined_mask_test.empty())
                bitwise_or(combined_mask_cam, combined_mask_test, combined_mask);

            resize(combined_mask, mask_show, Size(frame.cols, frame.rows), 0, 0, INTER_NEAREST);
            imshow("Mask", mask_show);
        }

        log_img = make_data_log_window(history, display_fps, static_cast<int>(cam_detections.size()), static_cast<int>(test_detections.size()));
        imshow("Data Log", log_img);

        if (is_recording && writer.isOpened())
            writer.write(frame);

        const int key = waitKey(1);
        if (key == 27 || key == 'q' || key == 'Q')
            break;

        if (key >= '1' && key <= '4')
            speed_mode = key - '0';

        if (key == 'm' || key == 'M')
            show_mask = show_mask ? 0 : 1;

        if (key == 't' || key == 'T')
            show_test_screen = show_test_screen ? 0 : 1;

        if (key == 's' || key == 'S')
        {
            if (!is_recording)
            {
                const string filename = "rgb_color_edge_tracking_output.avi";
                writer.open(filename, VideoWriter::fourcc('M', 'J', 'P', 'G'), real_fps, Size(frame.cols, frame.rows));
                if (writer.isOpened())
                {
                    is_recording = true;
                    cout << "영상 저장 시작: " << filename << endl;
                }
                else
                {
                    cerr << "VideoWriter를 열 수 없습니다." << endl;
                }
            }
            else
            {
                is_recording = false;
                writer.release();
                cout << "영상 저장 중지" << endl;
            }
        }
    }

    cap.release();
    if (writer.isOpened())
        writer.release();
    destroyAllWindows();

    cout << "프로그램 종료" << endl;
    return 0;
}
