#include "raylib.h"
#include <math.h>

// Структура для машины
struct Car {
    Vector3 position;
    float speed;
    float rotation;
    float maxSpeed;
    float acceleration;
};

int main(void) {
    // Инициализация окна
    const int screenWidth = 1280;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "Formula Racing - GitHub Edition");
    SetTargetFPS(60);

    // Камера от третьего лица
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 0.0f, 5.0f, -10.0f };
    camera.target = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    // Наша машина
    Car playerCar = { {0.0f, 0.5f, 0.0f}, 0.0f, 0.0f, 50.0f, 20.0f };

    // Трасса (просто длинная плоскость для теста)
    Vector3 trackSize = { 20.0f, 0.1f, 200.0f };

    // Вспомогательные переменные
    float wheelRotation = 0.0f;
    bool gameRunning = true;

    while (!WindowShouldClose() && gameRunning) {
        float deltaTime = GetFrameTime();

        // --- УПРАВЛЕНИЕ ---
        if (IsKeyDown(KEY_W)) {
            playerCar.speed += playerCar.acceleration * deltaTime;
        }
        if (IsKeyDown(KEY_S)) {
            playerCar.speed -= playerCar.acceleration * deltaTime;
        }
        
        // Ограничение скорости
        if (playerCar.speed > playerCar.maxSpeed) playerCar.speed = playerCar.maxSpeed;
        if (playerCar.speed < -playerCar.maxSpeed / 2) playerCar.speed = -playerCar.maxSpeed / 2;

        // Повороты (работают только на ходу)
        if (fabs(playerCar.speed) > 0.5f) {
            float turnSpeed = 90.0f * deltaTime * (playerCar.speed / playerCar.maxSpeed);
            if (IsKeyDown(KEY_A)) playerCar.rotation += turnSpeed;
            if (IsKeyDown(KEY_D)) playerCar.rotation -= turnSpeed;
        }

        // Трение (замедление)
        playerCar.speed *= 0.99f;

        // Движение машины
        float rad = playerCar.rotation * DEG2RAD;
        playerCar.position.x += sinf(rad) * playerCar.speed * deltaTime;
        playerCar.position.z += cosf(rad) * playerCar.speed * deltaTime;

        // Обновление камеры (следует за машиной)
        camera.position.x = playerCar.position.x - sinf(rad) * 8.0f;
        camera.position.z = playerCar.position.z - cosf(rad) * 8.0f;
        camera.position.y = playerCar.position.y + 4.0f;
        camera.target = playerCar.position;

        // Вращение колес (для визуала)
        wheelRotation += playerCar.speed * deltaTime * 10.0f;

        // --- ОТРИСОВКА ---
        BeginDrawing();
        ClearBackground(SKYBLUE);

        BeginMode3D(camera);

        // Рисуем трассу
        DrawCube((Vector3){0, 0, 100}, trackSize.x, trackSize.y, trackSize.z, DARKGRAY);
        // Разметка (линии)
        for (int i = -100; i < 300; i += 10) {
            DrawCube((Vector3){0, 0.05f, (float)i}, 0.5f, 0.05f, 5.0f, WHITE);
        }

        // Рисуем машину (корпус)
        rlPushMatrix();
            rlTranslatef(playerCar.position.x, playerCar.position.y, playerCar.position.z);
            rlRotatef(playerCar.rotation, 0, 1, 0);
            
            // Кузов (Красный)
            DrawCube((Vector3){0, 0.5f, 0}, 2.0f, 0.5f, 4.0f, RED);
            // Кабина
            DrawCube((Vector3){0, 0.8f, -0.5f}, 1.0f, 0.5f, 1.5f, BLACK);
            // Колеса (4 штуки)
            DrawCubeWires((Vector3){-1.0f, 0.2f, 1.2f}, 0.4f, 0.4f, 0.6f, BLACK); // Заднее левое
            DrawCubeWires((Vector3){ 1.0f, 0.2f, 1.2f}, 0.4f, 0.4f, 0.6f, BLACK); // Заднее правое
            DrawCubeWires((Vector3){-1.0f, 0.2f, -1.2f}, 0.4f, 0.4f, 0.6f, BLACK); // Переднее левое
            DrawCubeWires((Vector3){ 1.0f, 0.2f, -1.2f}, 0.4f, 0.4f, 0.6f, BLACK); // Переднее правое

            // Антикрыло
            DrawCube((Vector3){0, 1.2f, 1.8f}, 1.8f, 0.1f, 0.3f, BLACK);
        rlPopMatrix();

        EndMode3D();

        // --- ИНТЕРФЕЙС (HUD) ---
        DrawText(TextFormat("Speed: %.0f km/h", playerCar.speed * 10), 10, 10, 20, BLACK);
        DrawText("W - Gas, S - Brake, A/D - Turn", 10, 40, 20, DARKGRAY);
        DrawFPS(10, 70);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
