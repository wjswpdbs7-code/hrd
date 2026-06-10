#include <iostream>
#include <opencv2/opencv.hpp>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;
using namespace cv;

// 감정 상태 정의
enum CatEmotion {
    EMO_NORMAL, EMO_HAPPY, EMO_ANGRY, EMO_SHOCKED, EMO_SAD,
    EMO_WINK, EMO_SLEEPY, EMO_TIRED
};

const int WIN_W = 1000;
const int WIN_H = 750;

// 중력과 낙하 영향을 받는 실타래 입자 구조체
struct YarnParticle {
    Point2f pos;        // 현재 위치
    Point2f vel;        // 속도 벡터
    Scalar color;       // 입자 색상
    float alpha;        // 투명도
    float life;         // 남은 수명
};

// 글로벌 제어 변수들
Scalar g_catBodyColor = Scalar(245, 245, 250);
Scalar g_catEarColor = Scalar(210, 210, 230);
Point2f g_actualMousePos(500.f, 350.f);
bool g_isDrawing = false;
int g_currentEmotion = EMO_NORMAL;

// 동적 실타래 입자들을 관리하는 전역 벡터
vector<YarnParticle> g_yarnParticles;

// 그라데이션 배경 함수
void drawGradientBackground(Mat& img, int frameCount) {
    double timeFactor = frameCount * 0.02;
    int r1 = static_cast<int>((sin(timeFactor) + 1.0) * 40 + 30);
    int g1 = static_cast<int>((cos(timeFactor * 0.7) + 1.0) * 35 + 25);
    int b1 = static_cast<int>((sin(timeFactor * 1.3) + 1.0) * 50 + 40);

    int r2 = static_cast<int>((cos(timeFactor * 1.1) + 1.0) * 30 + 15);
    int g2 = static_cast<int>((sin(timeFactor * 0.5) + 1.0) * 45 + 30);
    int b2 = static_cast<int>((cos(timeFactor * 1.5) + 1.0) * 40 + 55);

    Scalar topColor(b1, g1, r1);
    Scalar bottomColor(b2, g2, r2);

    for (int y = 0; y < WIN_H; ++y) {
        double alpha = static_cast<double>(y) / WIN_H;
        Scalar rowColor = topColor * (1.0 - alpha) + bottomColor * alpha;
        img.row(y).setTo(rowColor);
    }
}
void drawCat(Mat& img, double cx, double cy, int rx, int ry, double angle, int frameCount) {
    int x = static_cast<int>(cx);
    int y = static_cast<int>(cy);

    int currentRx = rx;
    int currentRy = ry;
    int earOffsetY = 0;
    int earOffsetX = 0;

    if (g_currentEmotion == EMO_SHOCKED) {
        currentRx = static_cast<int>(rx * 0.85);
        currentRy = static_cast<int>(ry * 1.2);
        earOffsetY = -10;
    } else if (g_currentEmotion == EMO_SLEEPY || g_currentEmotion == EMO_TIRED) {
        currentRx = static_cast<int>(rx * 1.2);
        currentRy = static_cast<int>(ry * 0.8);
        earOffsetY = 10;
    } else if (g_currentEmotion == EMO_ANGRY) {
        earOffsetX = 8;
        earOffsetY = 5;
    } else if (g_currentEmotion == EMO_SAD) {
        currentRx = static_cast<int>(rx * 0.9);
        currentRy = static_cast<int>(ry * 0.95);
        earOffsetY = 12;
    }

    double rad = angle * CV_PI / 180.0;
    
    // 1. 관절형 꼬리
    vector<Point> tailPoints;
    for (int i = 0; i < 6; ++i) {
        double baseTailX = currentRx - 20 + i * 12;
        double baseTailY = currentRy - 25 - sin((frameCount + i * 5) * 0.15) * 12;
        
        int tX = x + static_cast<int>(baseTailX * cos(rad) - baseTailY * sin(rad));
        int tY = y + static_cast<int>(baseTailX * sin(rad) + baseTailY * cos(rad));
        tailPoints.push_back(Point(tX, tY));
    }
    for (size_t i = 0; i < tailPoints.size() - 1; ++i) {
        line(img, tailPoints[i], tailPoints[i+1], g_catBodyColor, 16 - static_cast<int>(i) * 2, LINE_AA);
        line(img, tailPoints[i], tailPoints[i+1], g_catEarColor, 6 - static_cast<int>(i), LINE_AA); 
    }

    // 2. 고양이 몸통 및 귀 그리기
    ellipse(img, Point(x, y), Size(currentRx, currentRy), angle, 0, 360, g_catBodyColor, -1, LINE_AA);

    int leftEarX = -static_cast<int>(currentRx * 0.55) - earOffsetX;
    int rightEarX = static_cast<int>(currentRx * 0.55) + earOffsetX;
    int finalEarY = -static_cast<int>(currentRy * 0.65) + earOffsetY;

    Point lePos(x + (leftEarX * cos(rad) - finalEarY * sin(rad)), y + (leftEarX * sin(rad) + finalEarY * cos(rad)));
    Point rePos(x + (rightEarX * cos(rad) - finalEarY * sin(rad)), y + (rightEarX * sin(rad) + finalEarY * cos(rad)));

    ellipse(img, lePos, Size(static_cast<int>(currentRx * 0.35), static_cast<int>(currentRy * 0.25)), angle - 60, 0, 360, g_catBodyColor, -1, LINE_AA);
    ellipse(img, lePos, Size(static_cast<int>(currentRx * 0.20), static_cast<int>(currentRy * 0.12)), angle - 60, 0, 360, g_catEarColor, -1, LINE_AA);
    ellipse(img, rePos, Size(static_cast<int>(currentRx * 0.35), static_cast<int>(currentRy * 0.25)), angle + 60, 0, 360, g_catBodyColor, -1, LINE_AA);
    ellipse(img, rePos, Size(static_cast<int>(currentRx * 0.20), static_cast<int>(currentRy * 0.12)), angle + 60, 0, 360, g_catEarColor, -1, LINE_AA);

    // 3. 시선 처리 눈동자
    int eyeBaseOffsetY = -static_cast<int>(currentRy * 0.1);
    int eyeBaseOffsetX_L = -static_cast<int>(currentRx * 0.3);
    int eyeBaseOffsetX_R = static_cast<int>(currentRx * 0.3);

    Point leftEyeBase(x + (eyeBaseOffsetX_L * cos(rad) - eyeBaseOffsetY * sin(rad)), y + (eyeBaseOffsetX_L * sin(rad) + eyeBaseOffsetY * cos(rad)));
    Point rightEyeBase(x + (eyeBaseOffsetX_R * cos(rad) - eyeBaseOffsetY * sin(rad)), y + (eyeBaseOffsetX_R * sin(rad) + eyeBaseOffsetY * cos(rad)));

    double dx_L = g_actualMousePos.x - leftEyeBase.x;
    double dy_L = g_actualMousePos.y - leftEyeBase.y;
    double dist_L = sqrt(dx_L * dx_L + dy_L * dy_L) + 0.001;
    double dx_R = g_actualMousePos.x - rightEyeBase.x;
    double dy_R = g_actualMousePos.y - rightEyeBase.y;
    double dist_R = sqrt(dx_R * dx_R + dy_R * dy_R) + 0.001;

    double lookRange = 5.0;
    Point leftPupilOffset(static_cast<int>((dx_L / dist_L) * lookRange), static_cast<int>((dy_L / dist_L) * lookRange));
    Point rightPupilOffset(static_cast<int>((dx_R / dist_R) * lookRange), static_cast<int>((dy_R / dist_R) * lookRange));

    Scalar faceColor(80, 80, 80);

    if (g_currentEmotion == EMO_NORMAL || g_currentEmotion == EMO_SHOCKED) {
        int eyeRad = (g_currentEmotion == EMO_SHOCKED) ? 9 : 6;
        int pupilRad = (g_currentEmotion == EMO_SHOCKED) ? 3 : 4;
        circle(img, leftEyeBase, eyeRad, Scalar(255, 255, 255), -1, LINE_AA);
        circle(img, rightEyeBase, eyeRad, Scalar(255, 255, 255), -1, LINE_AA);
        circle(img, leftEyeBase, eyeRad, faceColor, 1, LINE_AA);
        circle(img, rightEyeBase, eyeRad, faceColor, 1, LINE_AA);
        circle(img, leftEyeBase + leftPupilOffset, pupilRad, faceColor, -1, LINE_AA);
        circle(img, rightEyeBase + rightPupilOffset, pupilRad, faceColor, -1, LINE_AA);
    } 
    else if (g_currentEmotion == EMO_HAPPY) {
        ellipse(img, leftEyeBase + Point(0, 2), Size(8, 6), angle, 180, 360, faceColor, 2, LINE_AA);
        ellipse(img, rightEyeBase + Point(0, 2), Size(8, 6), angle, 180, 360, faceColor, 2, LINE_AA);
    } 
    else if (g_currentEmotion == EMO_ANGRY) {
        Point b1(-8, -6), b2(8, 2);
        line(img, leftEyeBase + Point(b1.x*cos(rad)-b1.y*sin(rad), b1.x*sin(rad)+b1.y*cos(rad)), leftEyeBase + Point(b2.x*cos(rad)-b2.y*sin(rad), b2.x*sin(rad)+b2.y*cos(rad)), faceColor, 3, LINE_AA);
        circle(img, leftEyeBase + leftPupilOffset, 3, Scalar(0, 0, 255), -1, LINE_AA);
        circle(img, rightEyeBase + rightPupilOffset, 3, Scalar(0, 0, 255), -1, LINE_AA);
    } 
    else if (g_currentEmotion == EMO_SAD) {
        line(img, leftEyeBase - Point(6, 4), leftEyeBase + Point(6, -4), faceColor, 2, LINE_AA);
        line(img, rightEyeBase - Point(6, 4), rightEyeBase + Point(6, -4), faceColor, 2, LINE_AA);
    } 
    else if (g_currentEmotion == EMO_WINK) {
        circle(img, leftEyeBase, 5, faceColor, -1, LINE_AA);
        line(img, rightEyeBase - Point(7, 0), rightEyeBase + Point(7, 0), faceColor, 3, LINE_AA);
    } 
    else if (g_currentEmotion == EMO_SLEEPY) {
        line(img, leftEyeBase - Point(7, -2), leftEyeBase + Point(7, 2), faceColor, 2, LINE_AA);
        line(img, rightEyeBase - Point(7, -2), rightEyeBase + Point(7, 2), faceColor, 2, LINE_AA);
    } 
    else { // EMO_TIRED
        line(img, leftEyeBase - Point(5, 5), leftEyeBase + Point(5, 5), faceColor, 2, LINE_AA);
        line(img, rightEyeBase - Point(5, 5), rightEyeBase + Point(5, 5), faceColor, 2, LINE_AA);
    }

    // 수염 및 코 묘사
    circle(img, Point(x, y + 5), 3, Scalar(150, 150, 180), -1, LINE_AA);
    line(img, Point(x - currentRx + 15, y + 5), Point(x - currentRx - 10, y + 2), faceColor, 1, LINE_AA);
    line(img, Point(x - currentRx + 15, y + 12), Point(x - currentRx - 12, y + 15), faceColor, 1, LINE_AA);
    line(img, Point(x + currentRx - 15, y + 5), Point(x + currentRx + 10, y + 2), faceColor, 1, LINE_AA);
    line(img, Point(x + currentRx - 15, y + 12), Point(x + currentRx + 12, y + 15), faceColor, 1, LINE_AA);
}
void on_mouse(int event, int x, int y, int flags, void* userdata) {
    Mat* img = (Mat*)userdata;
    g_actualMousePos = Point2f(static_cast<float>(x), static_cast<float>(y));

    switch(event) {
        case EVENT_LBUTTONDOWN:
            g_isDrawing = true;
            break;
        case EVENT_LBUTTONUP:
            g_isDrawing = false;
            break;
        case EVENT_RBUTTONDOWN:
            g_currentEmotion = (g_currentEmotion + 1) % 8;
            break;
        case EVENT_MBUTTONDOWN:
            if (x >= 0 && x < img->cols && y >= 0 && y < img->rows) {
                Vec3b pixel = img->at<Vec3b>(y, x);
                g_catBodyColor = Scalar(pixel[0], pixel[1], pixel[2]);
                
                // 에러 발생 부위 전면 수정: Vec3b 채널 데이터를 직접 개별 가중치 계산하여 대입
                g_catEarColor = Scalar(
                    saturate_cast<uchar>(pixel[0] * 0.9 + 15), 
                    saturate_cast<uchar>(pixel[1] * 0.8 + 15), 
                    saturate_cast<uchar>(pixel[2] * 0.95 + 25)
                );
            }
            break;
    }
}

int main() {
    srand(static_cast<unsigned int>(time(NULL)));
    Mat displayImg(WIN_H, WIN_W, CV_8UC3);
    namedWindow("Fluid Cat Park");
    setMouseCallback("Fluid Cat Park", on_mouse, (void*)&displayImg);

    // 유체 관성 물리 변수
    double catX = 500.0, catY = 350.0;
    double velX = 0.0, velY = 0.0;
    double liquidInertia = 0.04; 
    double liquidFriction = 0.91; 

    // 진동계 변수
    double stretch = 1.0, stretchVel = 0.0;
    double stiffness = 0.08;  
    double damping = 0.88;    
    
    const float GRAVITY = 0.25f; 
    int frameCount = 0;

    while (true) {
        int64 startTick = getTickCount();
        frameCount++;

        // 1. 그라데이션 배경 투사
        drawGradientBackground(displayImg, frameCount);

        // 2. 유체 관성 연산
        double accelX = (g_actualMousePos.x - catX) * liquidInertia;
        double accelY = (g_actualMousePos.y - catY) * liquidInertia;
        velX += accelX;
        velY += accelY;
        velX *= liquidFriction;
        velY *= liquidFriction;
        catX += velX;
        catY += velY;

        // 3. 이동 각도(Angle) 수립
        double movementSpeed = sqrt(velX * velX + velY * velY);
        double targetAngle = 0.0;
        if (movementSpeed > 0.5) {
            targetAngle = atan2(velY, velX) * 180.0 / CV_PI;
        }

        // 4. 물 풍선 출렁임(Stretch) 연산
        double targetStretch = 1.0 + (movementSpeed * 0.012);
        if (targetStretch > 1.4) targetStretch = 1.4;
        
        double springForce = (targetStretch - stretch) * stiffness;
        stretchVel += springForce;
        stretchVel *= damping;
        stretch += stretchVel;

        int radiusX = static_cast<int>(75 * stretch);
        int radiusY = static_cast<int>(65 * (2.0 - stretch));

        // 5. 실타래 입자 물리 엔진 (중력 낙하 및 페이드아웃)
        if (g_isDrawing && frameCount % 2 == 0) { 
            YarnParticle p;
            p.pos = Point2f(static_cast<float>(catX), static_cast<float>(catY));
            p.vel = Point2f(static_cast<float>(-velX * 0.3f + (rand() % 40 - 20) * 0.1f), 
                            static_cast<float>(-velY * 0.3f + (rand() % 20 - 30) * 0.1f));
            p.color = g_catBodyColor;
            p.alpha = 255.f;
            p.life = 1.0f; 
            g_yarnParticles.push_back(p);
        }

        // 입자 상태 업데이트 및 렌더링
        for (auto it = g_yarnParticles.begin(); it != g_yarnParticles.end();) {
            it->vel.y += GRAVITY;       
            it->pos += it->vel;         
            it->life -= 0.015f;         
            it->alpha = it->life * 255.f; 

            if (it->life <= 0.f || it->pos.y > WIN_H) {
                it = g_yarnParticles.erase(it); 
            } else {
                int pRadius = static_cast<int>(5 * it->life + 2);
                if(it->pos.x >= 0 && it->pos.x < WIN_W && it->pos.y >= 0 && it->pos.y < WIN_H) {
                    circle(displayImg, it->pos, pRadius, it->color, -1, LINE_AA);
                }
                ++it;
            }
        }

        // 6. 관성 위치에 유기적 고양이 투사
        drawCat(displayImg, catX, catY, radiusX, radiusY, targetAngle, frameCount);

        imshow("Fluid Cat Park", displayImg);

        // 60 프레임 하드웨어 주기 동기화
        double duration = (getTickCount() - startTick) / getTickFrequency();
        int delay = static_cast<int>((1.0 / 60.0 - duration) * 1000);
        if (delay < 1) delay = 1;

        if (waitKey(delay) == 27)
            break;
    }
    destroyAllWindows();
    return 0;
}
