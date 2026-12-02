#include "raylib.h"
#include <math.h>

int main(void)
{
    InitWindow(1000, 650, "Cinematica 3D: Lineal, Orbital y Oscilatorio");
    SetTargetFPS(60);

    Camera3D cam = { 0 };
    cam.target = { 0.0f, 1.0f, 0.0f };
    cam.up = { 0.0f, 1.0f, 0.0f };
    cam.fovy = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    float camAngulo = 0.0f;
    float camAltura = 7.0f;
    float camRadio = 17.0f;

    // 1. Movimiento Lineal (Cubo - Izquierda)
    Vector3 inicioLineal = { -8.0f, 1.0f, -5.0f };
    Vector3 finLineal    = { -5.0f, 5.5f,  5.0f };
    float velocidadLineal = 0.35f;

    // 2. Movimiento Orbital (Pirámide - Centro)
    float radioOrbita = 3.8f;
    float velocidadAng = 1.6f;

    // 3. Movimiento Oscilatorio (Esfera - Derecha, ahora en eje vertical Y)
    float amplitudOsc = 2.5f;
    float frecuenciaOsc = 3.2f;
    float alturaBaseOsc = 3.5f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        float tiempo = (float)GetTime();

        if (IsKeyDown(KEY_RIGHT)) camAngulo += 1.5f * dt;
        if (IsKeyDown(KEY_LEFT))  camAngulo -= 1.5f * dt;
        if (IsKeyDown(KEY_UP))    camAltura += 6.0f * dt;
        if (IsKeyDown(KEY_DOWN))  camAltura -= 6.0f * dt;

        if (camAltura < 1.5f)  camAltura = 1.5f;
        if (camAltura > 18.0f) camAltura = 18.0f;

        cam.position.x = sinf(camAngulo) * camRadio;
        cam.position.z = cosf(camAngulo) * camRadio;
        cam.position.y = camAltura;

        
        // 1. Lineal 
        float u = fmodf(tiempo * velocidadLineal, 1.0f);
        Vector3 posCubo = {
            inicioLineal.x + (finLineal.x - inicioLineal.x) * u,
            inicioLineal.y + (finLineal.y - inicioLineal.y) * u,
            inicioLineal.z + (finLineal.z - inicioLineal.z) * u
        };

        // 2. Orbital (Seno y Coseno en plano XZ)
        float anguloOrb = velocidadAng * tiempo;
        float orbX = radioOrbita * cosf(anguloOrb);
        float orbZ = radioOrbita * sinf(anguloOrb);

        // 3. Oscilatorio (Seno en eje Y)
        float posYEsfera = alturaBaseOsc + amplitudOsc * sinf(frecuenciaOsc * tiempo);

        
        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(cam);

            DrawGrid(24, 1.0f);

            
            DrawLine3D(inicioLineal, finLineal, GRAY);
            DrawSphere(inicioLineal, 0.2f, DARKGRAY);
            DrawSphere(finLineal, 0.2f, DARKGRAY);

            DrawCube(posCubo, 1.4f, 1.4f, 1.4f, SKYBLUE);
            DrawCubeWires(posCubo, 1.4f, 1.4f, 1.4f, DARKBLUE);

            
            // Pivote central de referencia
            DrawSphereWires({ 0.0f, 1.2f, 0.0f }, 0.8f, 10, 10, GRAY);

            // Pirámide de base cuadrada (4 lados, radio superior 0)
            DrawCylinder({ orbX, 0.2f, orbZ }, 0.0f, 1.1f, 2.0f, 4, ORANGE);
            DrawCylinderWires({ orbX, 0.2f, orbZ }, 0.0f, 1.1f, 2.0f, 4, MAROON);

            DrawLine3D({ 7.5f, alturaBaseOsc - amplitudOsc, 0.0f },
                       { 7.5f, alturaBaseOsc + amplitudOsc, 0.0f }, GRAY);

            DrawSphere({ 7.5f, posYEsfera, 0.0f }, 1.0f, PURPLE);
            DrawSphereWires({ 7.5f, posYEsfera, 0.0f }, 1.0f, 12, 12, DARKPURPLE);

        EndMode3D();

        //Interfaz
        DrawRectangle(10, 10, 440, 115, Fade(WHITE, 0.85f));
        DrawRectangleLines(10, 10, 440, 115, DARKGRAY);
        DrawText("CONTROLES DE CAMARA:", 20, 20, 16, BLACK);
        DrawText("- Flechas IZQ / DER: Orbitar | ARR / ABJ: Altura", 20, 42, 15, DARKGRAY);
        DrawText("Izq: Lineal LERP (Cubo) | Centro: Orbital (Piramide)", 20, 68, 13, DARKBLUE);
        DrawText("Der: Oscilatorio vertical (Esfera)", 20, 88, 13, DARKPURPLE);
        DrawText(TextFormat("Altura Esfera Y: %.2f", posYEsfera), 20, 105, 13, PURPLE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
