#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>
#include <vector> // vector 사용을 위해 추가

using namespace std;
using namespace cv;

// 물리 제어를 위한 전역 변수
bool isDragging = false;
int startX = 0, startY = 0;      
int currentX = 0, currentY = 0;  

float angleX = 0.0f, angleY = 0.0f;       
float velX = 0.0f, velY = 0.0f;           
float lastMouseX = 0.0f, lastMouseY = 0.0f; 

// 마우스 드래그 및 슬라이드 감지 콜백 함수
void onMouse(int event, int x, int y, int flags, void* userdata) {
    if (event == EVENT_LBUTTONDOWN) {
        isDragging = true;
        startX = x;
        startY = y;
        currentX = x;
        currentY = y;
        lastMouseX = (float)x;
        lastMouseY = (float)y;
        
        velX = 0.0f;
        velY = 0.0f;
    }
    else if (event == EVENT_MOUSEMOVE) {
        if (isDragging) {
            currentX = x;
            currentY = y;
            
            velY = ((float)x - lastMouseX) * 0.4f;
            velX = ((float)y - lastMouseY) * 0.4f;
            
            lastMouseX = (float)x;
            lastMouseY = (float)y;
        }
    }
    else if (event == EVENT_LBUTTONUP) {
        isDragging = false;
    }
}

int main() {
    // 1. 원본 고양이 이미지 로드 및 2배 확대
    const String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";
    Mat originalSrc = imread(folderPath + "oioi_cat.jpg");

    if (originalSrc.empty()) {
        cout << "이미지를 불러올 수 없습니다. 경로를 확인하세요." << endl;
        return -1;
    }

    Mat src;
    resize(originalSrc, src, Size(), 2.0, 2.0, INTER_CUBIC);

    namedWindow("3D Inertia Spinning Cat");
    setMouseCallback("3D Inertia Spinning Cat", onMouse);

    float w = (float)src.cols;
    float h = (float)src.rows;

    // [버그 근본 해결] 대괄호 대신 에러가 절대 나지 않는 vector 구조를 도입했습니다.
    vector<Point2f> srcPts;
    srcPts.push_back(Point2f(0, 0));
    srcPts.push_back(Point2f(w, 0));
    srcPts.push_back(Point2f(w, h));
    srcPts.push_back(Point2f(0, h));

    vector<Point2f> dstPts(4); // 4개 공간을 기본 할당
    Mat dst, M;

    cout << "▶ 고양이를 마우스로 누르고 휙 던지듯 슬라이드해 보세요! (ESC 종료)" << endl;

    // 2. 물리 렌더링 메인 루프
    while (true) {
        if (isDragging) {
            angleY += velY;
            angleX += velX;
        } else {
            angleY += velY;
            angleX += velX;

            // 마찰력 감속 가중치 (0.96f)
            velX *= 0.96f;
            velY *= 0.96f;

            if (abs(velX) < 0.01f) velX = 0.0f;
            if (abs(velY) < 0.01f) velY = 0.0f;
        }

        // 3. 3D 변환을 위한 라디안 계산
        float radX = angleX * 0.0174533f; 
        float radY = angleY * 0.0174533f;

        float sinX = sin(radX), cosX = cos(radX);
        float sinY = sin(radY), cosY = cos(radY);

        float cx = w / 2.0f;
        float cy = h / 2.0f;

        vector<Point2f> localPts;
        localPts.push_back(Point2f(-cx, -cy));
        localPts.push_back(Point2f(cx, -cy));
        localPts.push_back(Point2f(cx, cy));
        localPts.push_back(Point2f(-cx, cy));

        for (int i = 0; i < 4; i++) {
            float x3d = localPts[i].x * cosY;
            float y3d = localPts[i].y * cosX - localPts[i].x * sinY * sinX;
            float z3d = cx + localPts[i].x * sinY * cosX + localPts[i].y * sinX; 

            float fov = cx * 1.5f; 
            float scale = fov / (fov + z3d);

            dstPts[i].x = cx + x3d * scale;
            dstPts[i].y = cy + y3d * scale;
        }

        // 4. 투영 왜곡 행렬 연산 및 기하학 변환 적용
        M = getPerspectiveTransform(srcPts, dstPts);
        warpPerspective(src, dst, M, src.size(), INTER_LINEAR, BORDER_REFLECT_101);

        // 상단 정보 자막 출력
        string debugText = "VelX: " + to_string(velX).substr(0,4) + " | VelY: " + to_string(velY).substr(0,4);
        if (isDragging) debugText += " [SLIDING]";
        else if (velX != 0.0f || velY != 0.0f) debugText += " [INERTIA SPINNING]";
        
        putText(dst, debugText, Point(15, 35), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 0), 3);
        putText(dst, debugText, Point(15, 35), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 255, 255), 1);

        imshow("3D Inertia Spinning Cat", dst);

        if (waitKey(16) == 27) {
            break;
        }
    }

    destroyAllWindows();
    return 0;
}
