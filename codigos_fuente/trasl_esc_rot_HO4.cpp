#include "raylib.h"
#include "rlgl.h"
#include <math.h>

int main(void)
{
    InitWindow(1000, 650, "Transformaciones 3D: Traslacion, Rotacion y Escalamiento");
    SetTargetFPS(60);

    // Configuración de la cámara 3D
    Camera3D cam = { 0 };
    cam.target = { 0.0f, 1.0f, 0.0f };    // Siempre apunta al centro de la escena
    cam.up = { 0.0f, 1.0f, 0.0f };
    cam.fovy = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    // Variables para controlar la cámara
    float camAngulo = 0.0f;               // Ángulo horizontal en radianes
    float camAltura = 7.0f;               // Altura en el eje Y
    float camRadio = 17.0f;               // Distancia al centro

    // Posición base para la figura de traslación (Izquierda)
    Vector3 posBaseTraslacion = { -6.0f, 1.0f, -2.5f };

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        float tiempo = (float)GetTime();

        
        if (IsKeyDown(KEY_RIGHT)) camAngulo += 1.5f * dt;
        if (IsKeyDown(KEY_LEFT))  camAngulo -= 1.5f * dt;
        if (IsKeyDown(KEY_UP))    camAltura += 6.0f * dt;
        if (IsKeyDown(KEY_DOWN))  camAltura -= 6.0f * dt;

        // Límites para evitar que la cámara baje del suelo o suba demasiado
        if (camAltura < 1.5f)  camAltura = 1.5f;
        if (camAltura > 18.0f) camAltura = 18.0f;

        // Actualizar posición orbital de la cámara
        cam.position.x = sinf(camAngulo) * camRadio;
        cam.position.z = cosf(camAngulo) * camRadio;
        cam.position.y = camAltura;

        // 1. Traslación (oscila en el eje Z para no chocar con las demás figuras)
        float desplazamientoZ = 2.5f + sinf(tiempo * 2.0f) * 2.5f;
        Vector3 posActualCubo = { posBaseTraslacion.x, posBaseTraslacion.y, posBaseTraslacion.z + desplazamientoZ };

        // 2. Rotación (oscila suavemente o gira sobre el eje Y)
        float anguloRotacion = sinf(tiempo * 2.0f) * 90.0f;

        // 3. Escalamiento (oscila entre 0.5x y 1.5x de su tamaño original)
        float factorEscala = 1.0f + sinf(tiempo * 2.0f) * 0.5f;

        
        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(cam);

            DrawGrid(24, 1.0f);

            
            DrawCube(posBaseTraslacion, 2.0f, 2.0f, 2.0f, Fade(LIGHTGRAY, 0.5f));
            DrawCubeWires(posBaseTraslacion, 2.0f, 2.0f, 2.0f, DARKGRAY);

            // Cubo trasladado
            DrawCube(posActualCubo, 2.0f, 2.0f, 2.0f, RED);
            DrawCubeWires(posActualCubo, 2.0f, 2.0f, 2.0f, MAROON);

            
            rlPushMatrix();
                rlTranslatef(0.0f, 1.0f, 0.0f);
                rlRotatef(anguloRotacion, 0.0f, 1.0f, 0.0f); // Rota sobre su eje Y
                // Un cilindro con radio superior 0 y 3 lados forma una pirámide triangular
                DrawCylinder({ 0.0f, -1.0f, 0.0f }, 0.0f, 1.4f, 2.2f, 3, GREEN);
                DrawCylinderWires({ 0.0f, -1.0f, 0.0f }, 0.0f, 1.4f, 2.2f, 3, DARKGREEN);
            rlPopMatrix();

            
            DrawCylinderWires({ 6.0f, 0.0f, 0.0f }, 1.0f, 1.0f, 2.0f, 20, GRAY);

            rlPushMatrix();
                rlTranslatef(6.0f, 1.0f, 0.0f);
                rlScalef(factorEscala, factorEscala, factorEscala);
                DrawCylinder({ 0.0f, -1.0f, 0.0f }, 1.0f, 1.0f, 2.0f, 20, ORANGE);
                DrawCylinderWires({ 0.0f, -1.0f, 0.0f }, 1.0f, 1.0f, 2.0f, 20, BLACK);
            rlPopMatrix();

        EndMode3D();

        // Interfaz
        DrawRectangle(10, 10, 410, 115, Fade(WHITE, 0.85f));
        DrawRectangleLines(10, 10, 410, 115, DARKGRAY);
        DrawText("CONTROLES DE CAMARA:", 20, 20, 16, BLACK);
        DrawText("- Flechas IZQ / DER: Orbitar alrededor", 20, 42, 15, DARKGRAY);
        DrawText("- Flechas ARR / ABJ: Subir / Bajar camara", 20, 62, 15, DARKGRAY);
        DrawText("Izq: Traslacion (Cubo) | Centro: Rotacion (Triangulo)", 20, 86, 13, MAROON);
        DrawText("Der: Escalamiento (Cilindro)", 20, 104, 13, ORANGE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
