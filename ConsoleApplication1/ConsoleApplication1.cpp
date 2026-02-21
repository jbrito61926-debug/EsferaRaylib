#include "raylib.h"
#include <cmath>

int main() {
    const int screenWidth = 1024;
    const int screenHeight = 768;
    InitWindow(screenWidth, screenHeight, "Esfera Manipulable - Mouse");
    SetTargetFPS(60);

    const int RADIO = 6;
    const float TAMANO_CUBO = 0.8f;
    const float ESPACIADO = 1.0f;

    // ============================================
    // VARIABLES DE TRANSFORMACIÓN DE LA ESFERA
    // ============================================
    float rotacionX = 0.0f;  // Rotación acumulada eje X
    float rotacionY = 0.0f;  // Rotación acumulada eje Y
    float escalaEsfera = 1.0f;  // Zoom de la esfera

    // Estado del mouse para arrastre
    bool arrastrando = false;
    Vector2 posicionAnteriorMouse = { 0, 0 };
    float sensibilidadRotacion = 0.5f;
    float sensibilidadZoom = 0.1f;

    // Cámara fija (no orbital, observador estático)
    Camera3D camera = { 0 };
    camera.position = { 0.0f, 0.0f, 25.0f };  // Mirando desde Z
    camera.target = { 0.0f, 0.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose()) {

        // ========================================
        // ENTRADA DEL MOUSE - ROTACIÓN
        // ========================================
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            arrastrando = true;
            posicionAnteriorMouse = GetMousePosition();
        }

        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            arrastrando = false;
        }

        if (arrastrando) {
            Vector2 mouseActual = GetMousePosition();
            float deltaX = mouseActual.x - posicionAnteriorMouse.x;
            float deltaY = mouseActual.y - posicionAnteriorMouse.y;

            // Acumular rotación (invertir Y para movimiento natural)
            rotacionY += deltaX * sensibilidadRotacion;  // Horizontal rota alrededor de Y
            rotacionX -= deltaY * sensibilidadRotacion;  // Vertical rota alrededor de X

            posicionAnteriorMouse = mouseActual;
        }

        // ========================================
        // ENTRADA DEL MOUSE - ZOOM
        // ========================================
        float rueda = GetMouseWheelMove();
        if (rueda != 0) {
            escalaEsfera += rueda * sensibilidadZoom;
            // Limitar zoom
            if (escalaEsfera < 0.3f) escalaEsfera = 0.3f;
            if (escalaEsfera > 3.0f) escalaEsfera = 3.0f;
        }

        BeginDrawing();
        ClearBackground(Color{ 15, 15, 25, 255 });

        BeginMode3D(camera);

        DrawGrid(30, 1.0f);

        // ========================================
        // DIBUJAR ESFERA CON TRANSFORMACIONES
        // ========================================
        for (int x = -RADIO; x <= RADIO; x++) {
            for (int y = -RADIO; y <= RADIO; y++) {
                for (int z = -RADIO; z <= RADIO; z++) {

                    float distancia = sqrtf((float)(x * x) + (float)(y * y) + (float)(z * z));

                    if (distancia <= RADIO) {

                        // Posición original del cubo
                        Vector3 pos = {
                            x * ESPACIADO * escalaEsfera,
                            y * ESPACIADO * escalaEsfera,
                            z * ESPACIADO * escalaEsfera
                        };

                        // APLICAR ROTACIÓN (matriz de rotación manual)
                        // Rotación alrededor de X
                        float y1 = pos.y * cosf(rotacionX * DEG2RAD) - pos.z * sinf(rotacionX * DEG2RAD);
                        float z1 = pos.y * sinf(rotacionX * DEG2RAD) + pos.z * cosf(rotacionX * DEG2RAD);
                        pos.y = y1;
                        pos.z = z1;

                        // Rotación alrededor de Y
                        float x2 = pos.x * cosf(rotacionY * DEG2RAD) + pos.z * sinf(rotacionY * DEG2RAD);
                        float z2 = -pos.x * sinf(rotacionY * DEG2RAD) + pos.z * cosf(rotacionY * DEG2RAD);
                        pos.x = x2;
                        pos.z = z2;

                        // Color gradiente
                        float normalizado = distancia / RADIO;
                        Color colorCubo = Color{
                            static_cast<unsigned char>(255 * (1.0f - normalizado)),
                            static_cast<unsigned char>(100 + 155 * normalizado),
                            static_cast<unsigned char>(255 * normalizado),
                            255
                        };

                        // Tamaño también escala con el zoom
                        float tamano = TAMANO_CUBO * escalaEsfera;

                        DrawCube(pos, tamano, tamano, tamano, colorCubo);
                        DrawCubeWires(pos, tamano, tamano, tamano, Color{ 50, 50, 50, 100 });
                    }
                }
            }
        }

        // Ejes de referencia (fijos, no rotan con la esfera)
        DrawLine3D({ 0, 0, 0 }, { 8, 0, 0 }, RED);
        DrawLine3D({ 0, 0, 0 }, { 0, 8, 0 }, GREEN);
        DrawLine3D({ 0, 0, 0 }, { 0, 0, 8 }, BLUE);

        EndMode3D();

        // ========================================
        // INFORMACIÓN EN PANTALLA
        // ========================================
        DrawRectangle(10, 10, 400, 180, Color{ 0, 0, 0, 180 });
        DrawText("ESFERA MANIPULABLE", 20, 20, 20, RAYWHITE);
        DrawText("Arrastra: Rotar esfera | Rueda: Zoom", 20, 45, 16, YELLOW);
        DrawText(TextFormat("Rotacion X: %.1f°", rotacionX), 20, 70, 16, LIGHTGRAY);
        DrawText(TextFormat("Rotacion Y: %.1f°", rotacionY), 20, 90, 16, LIGHTGRAY);
        DrawText(TextFormat("Escala: %.2fx", escalaEsfera), 20, 110, 16, LIGHTGRAY);
        DrawText(TextFormat("Cubos: %d", (int)pow(RADIO * 2 + 1, 3)), 20, 130, 16, LIGHTGRAY);
        DrawText(TextFormat("FPS: %d", GetFPS()), 20, 155, 16, GREEN);

        // Indicador de arrastre
        if (arrastrando) {
            DrawCircle(GetMouseX(), GetMouseY(), 5, RED);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}