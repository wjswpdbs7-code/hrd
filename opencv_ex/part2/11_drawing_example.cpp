#include <iostream>
#include <opencv2/opencv.hpp>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;
using namespace cv;

// ==========================================
// 시스템 확장을 위한 열거형 정의
// ==========================================
enum CatEmotion {
    EMO_NORMAL, EMO_HAPPY, EMO_ANGRY, EMO_SHOCKED, EMO_SAD,
    EMO_DIZZY, EMO_WINK, EMO_SLEEPY, EMO_FEAR, EMO_TIRED
};

enum BounceType {
    BOUNCE_JELLY, BOUNCE_RUBBER, BOUNCE_STEEL, BOUNCE_SLIME, BOUNCE_GUM,
    BOUNCE_WOOD, BOUNCE_ICE, BOUNCE_CLAY, BOUNCE_PUDDING, BOUNCE_SUPER
};

enum ParkTheme {
    PARK_DAWN, PARK_MORNING, PARK_NOON, PARK_SUNSET, PARK_TWILIGHT,
    PARK_NIGHT, PARK_MIDNIGHT, PARK_AURORA, PARK_CYBER, PARK_STORM
};

// 물리 파라미터 구조체 
struct PhysicsPreset {
    double stiffness;
    double damping;
    double initialImpact;
};

// 너무 어둡지 않은 임의의 고양이 색상 생성
Scalar getRandomColor() {
    return Scalar(rand() % 136 + 120, rand() % 136 + 120, rand() % 136 + 120);
}

// 둥근 사각형 그리기 함수 (볼살 표현용)
void drawRoundedRect(Mat& img, Point pt1, Point pt2, Scalar color, int thickness, int lineType, int cornerRadius) {
    int w = abs(pt2.x - pt1.x);
    int h = abs(pt2.y - pt1.y);
    if(cornerRadius > w/2) cornerRadius = w/2;
    if(cornerRadius > h/2) cornerRadius = h/2;

    int t = (thickness < 0) ? -1 : thickness;

    rectangle(img, Rect(pt1.x + cornerRadius, pt1.y, w - 2*cornerRadius, h), color, t, lineType);
    rectangle(img, Rect(pt1.x, pt1.y + cornerRadius, w, h - 2*cornerRadius), color, t, lineType);

    circle(img, Point(pt1.x + cornerRadius, pt1.y + cornerRadius), cornerRadius, color, t, lineType);
    circle(img, Point(pt2.x - cornerRadius, pt1.y + cornerRadius), cornerRadius, color, t, lineType);
    circle(img, Point(pt1.x + cornerRadius, pt2.y - cornerRadius), cornerRadius, color, t, lineType);
    circle(img, Point(pt2.x - cornerRadius, pt2.y - cornerRadius), cornerRadius, color, t, lineType);
}

int main() {
    srand(time(NULL));
    const int WIN_W = 1000; 
    const int WIN_H = 750;

    double catX = 500, catY = 350;
    double speedX = 7.5, speedY = 5.5;
    Scalar catBodyColor = Scalar(245, 245, 250); 
    Scalar catEarColor = Scalar(210, 210, 230);

    double targetStretch = 1.0, currentStretch = 1.0, stretchVelocity = 0.0;
    int stretchDir = 1; 
    int hitTimer = 0, bgShockTimer = 0, frameCount = 0;

    CatEmotion currentEmotion = EMO_NORMAL;
    BounceType currentBounce = BOUNCE_JELLY;
    ParkTheme currentTheme = PARK_MORNING;

    PhysicsPreset physicsTable[10] = {
        {0.15, 0.82, 0.35}, {0.30, 0.92, 0.25}, {0.65, 0.60, 0.08},
        {0.05, 0.95, 0.50}, {0.08, 0.70, 0.40}, {0.45, 0.75, 0.15},
        {0.50, 0.88, 0.12}, {0.12, 0.50, 0.20}, {0.03, 0.80, 0.55},
        {0.40, 0.99, 0.45}
    };

    while (true) {
        Mat canvas(WIN_H, WIN_W, CV_8UC3);
        Scalar skyTop, skyBottom, landColor, treeColor;

        if (currentTheme == PARK_DAWN) {
            skyTop = Scalar(80, 30, 40); skyBottom = Scalar(160, 110, 90); landColor = Scalar(40, 45, 35); treeColor = Scalar(50, 60, 45);
        } else if (currentTheme == PARK_MORNING) {
            skyTop = Scalar(230, 180, 120); skyBottom = Scalar(255, 240, 200); landColor = Scalar(70, 130, 60); treeColor = Scalar(50, 100, 40);
        } else if (currentTheme == PARK_NOON) {
            skyTop = Scalar(240, 160, 60); skyBottom = Scalar(220, 210, 140); landColor = Scalar(90, 160, 50); treeColor = Scalar(60, 120, 40);
        } else if (currentTheme == PARK_SUNSET) {
            skyTop = Scalar(30, 40, 180); skyBottom = Scalar(100, 130, 240); landColor = Scalar(30, 50, 80); treeColor = Scalar(20, 40, 70);
        } else if (currentTheme == PARK_TWILIGHT) {
            skyTop = Scalar(60, 15, 80); skyBottom = Scalar(120, 60, 140); landColor = Scalar(35, 25, 50); treeColor = Scalar(45, 30, 60);
        } else if (currentTheme == PARK_NIGHT) {
            skyTop = Scalar(20, 10, 15); skyBottom = Scalar(50, 30, 45); landColor = Scalar(15, 25, 20); treeColor = Scalar(20, 30, 25);
        } else if (currentTheme == PARK_MIDNIGHT) {
            skyTop = Scalar(5, 0, 5); skyBottom = Scalar(15, 10, 25); landColor = Scalar(5, 10, 10); treeColor = Scalar(8, 15, 12);
        } else if (currentTheme == PARK_AURORA) {
            skyTop = Scalar(120, 230, 80); skyBottom = Scalar(60, 40, 100); landColor = Scalar(40, 30, 50); treeColor = Scalar(70, 100, 60);
        } else if (currentTheme == PARK_CYBER) {
            skyTop = Scalar(255, 10, 100); skyBottom = Scalar(50, 5, 50); landColor = Scalar(20, 0, 20); treeColor = Scalar(0, 255, 255);
        } else {
            skyTop = Scalar(60, 60, 60); skyBottom = Scalar(110, 110, 110); landColor = Scalar(30, 35, 30); treeColor = Scalar(40, 45, 40);
        }

        if (bgShockTimer > 0) {
            skyTop += Scalar(35, 35, 35) * (bgShockTimer / 12.0);
            skyBottom += Scalar(20, 20, 20) * (bgShockTimer / 12.0);
        }

        for (int y = 0; y < WIN_H; ++y) {
            float alpha = (float)y / WIN_H;
            canvas.row(y).setTo(skyTop * (1.0f - alpha) + skyBottom * alpha);
        }

        double shockOffset = (bgShockTimer > 0) ? sin(frameCount * 2.0) * bgShockTimer * 2.0 : 0;

        for (int x = 0; x < WIN_W; x += 2) {
            int mountainY = 500 + (int)(40 * sin(x * 0.006 + 1.2) + shockOffset * 0.4);
            if (mountainY < WIN_H) line(canvas, Point(x, mountainY), Point(x, WIN_H), treeColor * 0.7, 2);
            
            int hillY = 600 + (int)(25 * cos(x * 0.01) + shockOffset);
            if (hillY < WIN_H) line(canvas, Point(x, hillY), Point(x, WIN_H), landColor, 2);
        }

        rectangle(canvas, Rect(180, 570 + (int)shockOffset, 120, 12), Scalar(40, 50, 70), -1, LINE_AA);
        line(canvas, Point(210, 582 + (int)shockOffset), Point(210, 620 + (int)shockOffset), Scalar(30, 30, 30), 4);
        line(canvas, Point(270, 582 + (int)shockOffset), Point(270, 620 + (int)shockOffset), Scalar(30, 30, 30), 4);
        // --- 2. 물리 프리셋 매핑 및 출렁임 연산 ---
        PhysicsPreset phys = physicsTable[currentBounce];
        double force = (targetStretch - currentStretch) * phys.stiffness;
        stretchVelocity += force;
        stretchVelocity *= phys.damping;
        currentStretch += stretchVelocity;

        int radiusX = 85, radiusY = 75; 
        if (stretchDir == 1) {
            radiusX = (int)(85 * currentStretch);
            radiusY = (int)(75 * (2.0 - currentStretch));
        } else {
            radiusX = (int)(85 * (2.0 - currentStretch));
            radiusY = (int)(75 * currentStretch);
        }

        int x = (int)catX;
        int y = (int)catY;

        // --- 3. 고양이 디테일 요소 묘사: 살랑이는 리얼 관절 꼬리 ---
        vector<Point> tailPoints;
        for (int i = 0; i < 6; ++i) {
            int tX = x + radiusX - 20 + i * 15;
            int tY = y + radiusY - 30 - (int)(sin((frameCount + i * 5) * 0.1) * 15);
            tailPoints.push_back(Point(tX, tY));
        }
        for (size_t i = 0; i < tailPoints.size() - 1; ++i) {
            line(canvas, tailPoints[i], tailPoints[i+1], catBodyColor, 18 - (int)i * 2, LINE_AA);
            line(canvas, tailPoints[i], tailPoints[i+1], catEarColor, 8 - (int)i, LINE_AA); 
        }

        // --- 4. 디테일 입체 귀 배치 ---
        int leftEarX = x - (int)(radiusX * 0.6), rightEarX = x + (int)(radiusX * 0.6);
        int earY = y - (int)(radiusY * 0.65);
        ellipse(canvas, Point(leftEarX, earY), Size((int)(radiusX * 0.4), (int)(radiusY * 0.25)), -60, 0, 360, catBodyColor, -1, LINE_AA);
        ellipse(canvas, Point(leftEarX + 2, earY + 2), Size((int)(radiusX * 0.22), (int)(radiusY * 0.12)), -60, 0, 360, catEarColor, -1, LINE_AA);
        ellipse(canvas, Point(rightEarX, earY), Size((int)(radiusX * 0.4), (int)(radiusY * 0.25)), 60, 0, 360, catBodyColor, -1, LINE_AA);
        ellipse(canvas, Point(rightEarX - 2, earY + 2), Size((int)(radiusX * 0.22), (int)(radiusY * 0.12)), 60, 0, 360, catEarColor, -1, LINE_AA);

        // --- 5. 사실적 볼살 외곽라인 드로잉 ---
        drawRoundedRect(canvas, Point(x - radiusX, y - radiusY), Point(x + radiusX, y + radiusY), catBodyColor, -1, LINE_AA, 40);
        ellipse(canvas, Point(x, y + radiusY - 20), Size(radiusX - 10, 20), 0, 0, 360, catEarColor * 0.9, -1, LINE_AA);

        // --- 6. 10가지 역동적 표정 시스템 ---
        int lx = x - 25, rx = x + 25, ey = y - 8;

        if (hitTimer > 0) {
            line(canvas, Point(lx-10, ey-10), Point(lx+10, ey+10), Scalar(40,40,40), 4, LINE_AA);
            line(canvas, Point(lx-10, ey+10), Point(lx+10, ey-10), Scalar(40,40,40), 4, LINE_AA);
            line(canvas, Point(rx-10, ey-10), Point(rx+10, ey+10), Scalar(40,40,40), 4, LINE_AA);
            line(canvas, Point(rx-10, ey+10), Point(rx+10, ey-10), Scalar(40,40,40), 4, LINE_AA);
            circle(canvas, Point(x, y + 20), 14, Scalar(30,30,50), -1, LINE_AA); 
        } 
        else {
            // 안전한 그리기 루틴 바인딩을 위한 개별 블록화 처리
            Scalar irisNormal = Scalar(40, 210, 240);
            if (currentEmotion == EMO_NORMAL) {
                for(int cx : {lx, rx}) {
                    circle(canvas, Point(cx, ey), 14, Scalar(255,255,255), -1, LINE_AA);
                    circle(canvas, Point(cx, ey), 12, irisNormal, -1, LINE_AA);
                    circle(canvas, Point(cx, ey), 5, Scalar(20,20,20), -1, LINE_AA);
                    circle(canvas, Point(cx-3, ey-3), 3, Scalar(255,255,255), -1, LINE_AA);
                }
                line(canvas, Point(x, y+8), Point(x-8, y+16), Scalar(30,30,30), 3, LINE_AA);
                line(canvas, Point(x, y+8), Point(x+8, y+16), Scalar(30,30,30), 3, LINE_AA);
            } 
            else if (currentEmotion == EMO_HAPPY) {
                ellipse(canvas, Point(lx, ey+5), Size(14, 10), 0, 180, 360, Scalar(30,30,30), 4, LINE_AA);
                ellipse(canvas, Point(rx, ey+5), Size(14, 10), 0, 180, 360, Scalar(30,30,30), 4, LINE_AA);
                ellipse(canvas, Point(x, y+10), Size(10, 8), 0, 0, 180, Scalar(80, 80, 255), -1, LINE_AA);
            } 
            else if (currentEmotion == EMO_ANGRY) {
                // 왼쪽 눈 (Red)
                circle(canvas, Point(lx, ey), 14, Scalar(255,255,255), -1, LINE_AA); circle(canvas, Point(lx, ey), 12, Scalar(30, 50, 240), -1, LINE_AA); circle(canvas, Point(lx, ey), 8, Scalar(20,20,20), -1, LINE_AA);
                // 오른쪽 눈 (Blue)
                circle(canvas, Point(rx, ey), 14, Scalar(255,255,255), -1, LINE_AA); circle(canvas, Point(rx, ey), 12, Scalar(240, 150, 20), -1, LINE_AA); circle(canvas, Point(rx, ey), 8, Scalar(20,20,20), -1, LINE_AA);
                line(canvas, Point(lx-15, ey-12), Point(lx+15, ey-2), Scalar(20,20,20), 4, LINE_AA);
                line(canvas, Point(rx+15, ey-12), Point(rx-15, ey-2), Scalar(20,20,20), 4, LINE_AA);
                line(canvas, Point(x-8, y+16), Point(x+8, y+16), Scalar(30,30,30), 4, LINE_AA);
            } 
            else if (currentEmotion == EMO_SHOCKED) {
                for(int cx : {lx+3, rx-3}) {
                    circle(canvas, Point(cx, ey), 14, Scalar(255,255,255), -1, LINE_AA); circle(canvas, Point(cx, ey), 12, Scalar(50, 245, 100), -1, LINE_AA); circle(canvas, Point(cx, ey), 2, Scalar(20,20,20), -1, LINE_AA);
                }
                circle(canvas, Point(x, y+18), 12, Scalar(30,30,30), -1, LINE_AA);
            } 
            else if (currentEmotion == EMO_SAD) {
                for(int cx : {lx, rx}) {
                    circle(canvas, Point(cx, ey), 14, Scalar(255,255,255), -1, LINE_AA); circle(canvas, Point(cx, ey), 12, Scalar(220, 120, 100), -1, LINE_AA); circle(canvas, Point(cx, ey), 6, Scalar(20,20,20), -1, LINE_AA);
                }
                circle(canvas, Point(lx-5, ey+12), 5, Scalar(255, 200, 100), -1, LINE_AA);
                circle(canvas, Point(rx+5, ey+12), 5, Scalar(255, 200, 100), -1, LINE_AA);
                ellipse(canvas, Point(x, y+18), Size(8, 6), 0, 180, 360, Scalar(30,30,30), 3, LINE_AA);
            } 
            else if (currentEmotion == EMO_DIZZY) {
                ellipse(canvas, Point(lx, ey), Size(12,12), 0, 0, 360, Scalar(30,30,30), 3, LINE_AA);
                ellipse(canvas, Point(rx, ey), Size(12,12), 0, 0, 360, Scalar(30,30,30), 3, LINE_AA);
                ellipse(canvas, Point(x, y+14), Size(15, 6), frameCount*5, 0, 360, Scalar(30,30,30), 3, LINE_AA);
            } 
            else if (currentEmotion == EMO_WINK) {
                circle(canvas, Point(lx, ey), 14, Scalar(255,255,255), -1, LINE_AA); circle(canvas, Point(lx, ey), 12, irisNormal, -1, LINE_AA); circle(canvas, Point(lx, ey), 5, Scalar(20,20,20), -1, LINE_AA);
                line(canvas, Point(rx-12, ey), Point(rx+12, ey), Scalar(30,30,30), 4, LINE_AA);
                line(canvas, Point(x, y+8), Point(x+10, y+14), Scalar(30,30,30), 3, LINE_AA);
            } 
            else if (currentEmotion == EMO_SLEEPY) {
                line(canvas, Point(lx-12, ey+2), Point(lx+12, ey+5), Scalar(50,50,50), 4, LINE_AA);
                line(canvas, Point(rx-12, ey+2), Point(rx+12, ey+5), Scalar(50,50,50), 4, LINE_AA);
                putText(canvas, "Zzz..", Point(x+radiusX, y-50), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(255,255,255), 2);
            } 
            else if (currentEmotion == EMO_FEAR) {
                for(int cx : {lx, rx}) {
                    circle(canvas, Point(cx, ey), 14, Scalar(255,255,255), -1, LINE_AA); circle(canvas, Point(cx, ey), 12, Scalar(20, 20, 20), -1, LINE_AA); circle(canvas, Point(cx, ey), 1, Scalar(20,20,20), -1, LINE_AA);
                }
            } 
            else { // EMO_TIRED
                for(int cx : {lx, rx}) {
                    circle(canvas, Point(cx, ey), 14, Scalar(255,255,255), -1, LINE_AA); circle(canvas, Point(cx, ey), 12, Scalar(100, 150, 150), -1, LINE_AA); circle(canvas, Point(cx, ey), 4, Scalar(20,20,20), -1, LINE_AA);
                }
                ellipse(canvas, Point(lx, ey+12), Size(15, 5), 0, 0, 180, Scalar(80,50,50), -1, LINE_AA);
                ellipse(canvas, Point(rx, ey+12), Size(15, 5), 0, 0, 180, Scalar(80,50,50), -1, LINE_AA);
            }
        }
        // --- 7. 코와 수염 묘사 ---
        Point nosePt(x, y + 6);
        vector<Point> noseTri;
        noseTri.push_back(Point(nosePt.x-5, nosePt.y-2));
        noseTri.push_back(Point(nosePt.x+5, nosePt.y-2));
        noseTri.push_back(Point(nosePt.x, nosePt.y+4));
        fillConvexPoly(canvas, noseTri, Scalar(150, 160, 255), LINE_AA);

        int wOsc = (hitTimer > 0) ? 12 : ((frameCount % 10 < 5) ? 3 : -3);
        Scalar wColor = Scalar(80, 80, 80);
        for(int i : {-1, 1}) { 
            line(canvas, Point(x + i*(radiusX-15), y+10), Point(x + i*(radiusX+25), y+5 - wOsc), wColor, 2, LINE_AA);
            line(canvas, Point(x + i*(radiusX-15), y+16), Point(x + i*(radiusX+25), y+16), wColor, 2, LINE_AA);
            line(canvas, Point(x + i*(radiusX-15), y+22), Point(x + i*(radiusX+25), y+27 + wOsc), wColor, 2, LINE_AA);
        }

        // --- 8. 화면 출력 및 프레임레이트 제어 (60 FPS) ---
        imshow("Dynamic Ultimate Cat Park", canvas);
        if (waitKey(1000 / 60) == 27) break;

        catX += speedX;
        catY += speedY;
        frameCount++;

        if (hitTimer > 0) hitTimer--;
        if (bgShockTimer > 0) bgShockTimer--;

        // --- 9. 스마트 벽 충돌 처리기 및 랜덤 테마 파크 스위칭 (10개씩) ---
        bool hasHit = false;

        if (catX - 85 < 0) { catX = 85; speedX = -speedX; hasHit = true; stretchDir = 1; currentStretch = physicsTable[currentBounce].initialImpact; }
        else if (catX + 85 > WIN_W) { catX = WIN_W - 85; speedX = -speedX; hasHit = true; stretchDir = 1; currentStretch = physicsTable[currentBounce].initialImpact; }

        if (catY - 75 < 0) { catY = 75; speedY = -speedY; hasHit = true; stretchDir = 2; currentStretch = physicsTable[currentBounce].initialImpact; }
        else if (catY + 75 > WIN_H) { catY = WIN_H - 75; speedY = -speedY; hasHit = true; stretchDir = 2; currentStretch = physicsTable[currentBounce].initialImpact; }

        if (hasHit) {
            catBodyColor = getRandomColor();
            catEarColor = catBodyColor * 0.8;

            // 벽에 충돌할 때마다 10개 요소 전부 순차 변환
            currentEmotion = static_cast<CatEmotion>((currentEmotion + 1) % 10);
            currentBounce  = static_cast<BounceType>((currentBounce + 1) % 10);
            currentTheme   = static_cast<ParkTheme>((currentTheme + 1) % 10);

            hitTimer = 16;       
            bgShockTimer = 12;   
            stretchVelocity = 0.35; 
        }
    }

    destroyAllWindows();
    return 0;
}
