#include "raylib.h"

#include <cmath>

// Minimal top-down highway skeleton.
// World units are metres; the camera does the conversion to pixels.

namespace {

constexpr int   kScreenWidth  = 1280;
constexpr int   kScreenHeight = 720;
constexpr float kLaneWidth    = 3.5f;   // metres
constexpr int   kLaneCount    = 4;
constexpr float kPixelsPerMetre = 24.0f;
constexpr float kRoadLength   = 400.0f; // metres of road drawn

struct Vehicle {
    float x;      // metres, along the road
    int   lane;   // 0 .. kLaneCount-1
    float speed;  // metres per second
    Color color;
};

float LaneCentreY(int lane)
{
    // Centre the whole carriageway around y = 0.
    const float totalWidth = kLaneCount * kLaneWidth;
    return -totalWidth * 0.5f + kLaneWidth * (lane + 0.5f);
}

} // namespace

int main()
{
    InitWindow(kScreenWidth, kScreenHeight, "Highway simulation");
    SetTargetFPS(60);

    Camera2D camera{};
    camera.offset   = {kScreenWidth * 0.25f, kScreenHeight * 0.5f};
    camera.target   = {0.0f, 0.0f};
    camera.rotation = 0.0f;
    camera.zoom     = kPixelsPerMetre;

    Vehicle cars[] = {
        {  20.0f, 1, 25.0f, RED    },
        {  80.0f, 2, 22.0f, BLUE   },
        { 140.0f, 0, 28.0f, GREEN  },
        { 200.0f, 3, 20.0f, ORANGE },
    };

    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();

        // Camera controls: pan along the road, zoom with the wheel.
        const float panSpeed = 30.0f / camera.zoom;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) camera.target.x += panSpeed * 100.0f * dt;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  camera.target.x -= panSpeed * 100.0f * dt;
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    camera.target.y -= panSpeed * 100.0f * dt;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  camera.target.y += panSpeed * 100.0f * dt;

        camera.zoom *= std::pow(1.1f, GetMouseWheelMove());
        camera.zoom = std::fmax(2.0f, std::fmin(camera.zoom, 120.0f));

        for (Vehicle& car : cars) {
            car.x += car.speed * dt;
            if (car.x > kRoadLength) {
                car.x -= kRoadLength;
            }
        }

        BeginDrawing();
        ClearBackground(DARKGREEN);

        BeginMode2D(camera);

        // Road surface.
        const float halfWidth = kLaneCount * kLaneWidth * 0.5f;
        DrawRectangleRec({0.0f, -halfWidth, kRoadLength, halfWidth * 2.0f}, DARKGRAY);

        // Lane markings.
        for (int lane = 1; lane < kLaneCount; ++lane) {
            const float y = -halfWidth + lane * kLaneWidth;
            for (float x = 0.0f; x < kRoadLength; x += 10.0f) {
                DrawRectangleRec({x, y - 0.1f, 5.0f, 0.2f}, RAYWHITE);
            }
        }

        // Vehicles.
        for (const Vehicle& car : cars) {
            DrawRectangleRec(
                {car.x, LaneCentreY(car.lane) - 0.9f, 4.5f, 1.8f},
                car.color);
        }

        EndMode2D();

        DrawFPS(10, 10);
        DrawText("WASD / arrows: pan   mouse wheel: zoom", 10, kScreenHeight - 30, 18, RAYWHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
