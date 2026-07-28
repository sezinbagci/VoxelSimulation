#include "raylib.h"
#include "raymath.h"

#include "imgui.h"
#include "rlImGui.h"

#include <cmath>

int main()
{
    const int screenWidth = 1280;
    const int screenHeight = 720;

    InitWindow(
        screenWidth,
        screenHeight,
        "Voxel Simulation"
    );

    SetTargetFPS(60);

    Camera3D camera = {};

    camera.position = {
        12.0f,
        10.0f,
        12.0f
    };

    camera.target = {
        0.0f,
        2.0f,
        0.0f
    };

    camera.up = {
        0.0f,
        1.0f,
        0.0f
    };

    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    bool showDebugPanel = false;

    DisableCursor();
    rlImGuiSetup(true);

    while (!WindowShouldClose())
    {
        /*
         * F1 ile geliştirici paneli ile
         * kamera kontrolü arasında geçiş yapılır.
         */
        if (IsKeyPressed(KEY_F1))
        {
            showDebugPanel =
                !showDebugPanel;

            if (showDebugPanel)
            {
                EnableCursor();
            }
            else
            {
                DisableCursor();
            }
        }

        if (!showDebugPanel)
        {
            UpdateCamera(
                &camera,
                CAMERA_FIRST_PERSON
            );
        }

        BeginDrawing();

        ClearBackground(
            Color{135, 206, 235, 255}
        );

        BeginMode3D(camera);

        /*
         * Geçici voxel arazi:
         * Zemindeki her blok ayrı bir küptür.
         */
        for (int x = -10; x <= 10; x++)
        {
            for (int z = -10; z <= 10; z++)
            {
                const float heightValue =
                    std::sin(
                        static_cast<float>(x) *
                        0.35f
                    ) +
                    std::cos(
                        static_cast<float>(z) *
                        0.35f
                    );

                const int columnHeight =
                    1 +
                    static_cast<int>(
                        std::round(
                            heightValue
                        )
                    );

                const int safeHeight =
                    columnHeight < 1
                        ? 1
                        : columnHeight;

                for (
                    int y = 0;
                    y < safeHeight;
                    y++
                )
                {
                    Color blockColor;

                    if (y == safeHeight - 1)
                    {
                        blockColor =
                            Color{
                                90,
                                170,
                                80,
                                255
                            };
                    }
                    else
                    {
                        blockColor =
                            Color{
                                125,
                                85,
                                55,
                                255
                            };
                    }

                    Vector3 blockPosition = {
                        static_cast<float>(x),
                        static_cast<float>(y),
                        static_cast<float>(z)
                    };

                    DrawCube(
                        blockPosition,
                        1.0f,
                        1.0f,
                        1.0f,
                        blockColor
                    );

                    DrawCubeWires(
                        blockPosition,
                        1.0f,
                        1.0f,
                        1.0f,
                        Fade(BLACK, 0.18f)
                    );
                }
            }
        }

        DrawGrid(
            40,
            1.0f
        );

        EndMode3D();

        DrawText(
            "VOXEL SIMULATION",
            25,
            20,
            28,
            DARKBLUE
        );

        DrawText(
            "WASD: Hareket | Mouse: Bakis | F1: Debug Panel",
            25,
            58,
            18,
            DARKGRAY
        );

        if (!showDebugPanel)
        {
            const int centerX =
                screenWidth / 2;

            const int centerY =
                screenHeight / 2;

            DrawLine(
                centerX - 8,
                centerY,
                centerX + 8,
                centerY,
                WHITE
            );

            DrawLine(
                centerX,
                centerY - 8,
                centerX,
                centerY + 8,
                WHITE
            );
        }

        rlImGuiBegin();

        if (showDebugPanel)
        {
            ImGui::Begin(
                "Voxel Developer Panel",
                &showDebugPanel
            );

            ImGui::Text(
                "FPS: %d",
                GetFPS()
            );

            ImGui::Separator();

            ImGui::Text(
                "Camera Position"
            );

            ImGui::Text(
                "X: %.2f",
                camera.position.x
            );

            ImGui::Text(
                "Y: %.2f",
                camera.position.y
            );

            ImGui::Text(
                "Z: %.2f",
                camera.position.z
            );

            ImGui::Separator();

            ImGui::Text(
                "Dunyadaki blok sayisi: 441+"
            );

            ImGui::Text(
                "F1 ile kamera kontrolune don"
            );

            ImGui::End();
        }

        rlImGuiEnd();

        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();

    return 0;
}