#include <iostream>
#include <opencv2/opencv.hpp> 

using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

const int cam_w = 640;
const int cam_h = 480;

int main()
{
    VideoCapture cap(0, CAP_V4L2); 
    if (!cap.isOpened()) { 
        cerr << "카메라 열기 실패!" << endl; 
        return -1; 
    }

    cap.set(CAP_PROP_FOURCC, VideoWriter::fourcc('M', 'J', 'P', 'G')); 
    cap.set(CAP_PROP_FRAME_WIDTH, cam_w); 
    cap.set(CAP_PROP_FRAME_HEIGHT, cam_h); 
    cap.set(CAP_PROP_FPS, 30); 

    double fps = 30.0;
    int fourcc = VideoWriter::fourcc('X', 'V', 'I', 'D'); 
    
    VideoWriter outputVideo(folderPath + "file_roi_input.avi", fourcc, fps, Size(cam_w, cam_h)); 
    if (!outputVideo.isOpened()) {
        cerr << "비디오 저장 파일 열기 실패!" << endl;
        return -1;
    }

    Mat frame, edge;
    int low_th = 50;
    int high_th = 150;
    // 버그 방지: h_thresh가 0이 되면 HoughLines에서 에러가 날 수 있으므로 초기값을 50 이상으로 권장합니다.
    int h_thresh = 100; 

    namedWindow("frame");
    createTrackbar("lowthreshold", "frame", &low_th, 255);
    createTrackbar("highthreshold", "frame", &high_th, 255);
    createTrackbar("hough_thresh", "frame", &h_thresh, 255); 

    // 🔥 수정: HoughLines는 (rho, theta)를 반환하므로 Vec2f를 사용해야 합니다.
    vector<Vec2f> lines; 
    Point pt1, pt2; 
    float rho, theta, sin_t, cos_t, y0, x0, alpha; 

    for (int i = 0; i < 10000; i++) { 
        cap >> frame; 
        if (frame.empty()) {
            cerr << "프레임 복사 실패!" << endl;
            break;
        }

        // 캐니 에지 검출 연산
        Canny(frame, edge, low_th, high_th);
        
        // 🔥 예외 처리: h_thresh가 트랙바 조작으로 0이 되면 오류가 나므로 최소 1로 제한
        int actual_thresh = (h_thresh == 0) ? 1 : h_thresh;
        HoughLines(edge, lines, 1, CV_PI / 180, actual_thresh);

        for (size_t j = 0; j < lines.size(); j++) {
            rho = lines[j][0];
            theta = lines[j][1];
            sin_t = sin(theta);
            cos_t = cos(theta);
            
            // 🔥 수정: 삼각함수와 기하학적 매핑 공식 수정 (기존 부호/공식의 오류 교정)
            x0 = cos_t * rho;
            y0 = sin_t * rho;
            alpha = 1000; // 직선을 화면 끝까지 늘리기 위한 임의의 큰 값
            
            pt1.x = cvRound(x0 + alpha * (-sin_t));
            pt1.y = cvRound(y0 + alpha * (cos_t));
            pt2.x = cvRound(x0 - alpha * (-sin_t));
            pt2.y = cvRound(y0 - alpha * (cos_t));
            
            line(frame, pt1, pt2, Scalar(0, 255, 0), 2); 
        }

        // 비디오 파일 저장 (선이 그려진 원본 프레임 저장)
        outputVideo.write(frame);

        imshow("frame", frame);
        imshow("edge", edge); 
        
        if (waitKey(30) == 27) { 
            break; 
        }
    } 

    cap.release(); 
    outputVideo.release(); 
    destroyAllWindows(); 

    return 0;
}
