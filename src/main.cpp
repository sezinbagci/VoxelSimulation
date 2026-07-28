#include "World.h"

#include "raylib.h"

#include "imgui.h"
#include "rlImGui.h"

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
        14.0f,
        12.0f,
        14.0f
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
    camera.projection =
        CAMERA_PERSPECTIVE;

    /*
     * Dünya artık kendi sınıfı tarafından
     * oluşturulup yönetiliyor.
     */
    World world(
        31,
        31
    );

    bool showDebugPanel = false;

    DisableCursor();
    rlImGuiSetup(true);

    while (!WindowShouldClose())
    {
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
            Color{
                135,
                206,
                235,
                255
            }
        );

        BeginMode3D(camera);

        world.Draw();

        DrawGrid(
            50,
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
                "World Size: %d x %d",
                world.GetWidth(),
                world.GetDepth()
            );

            ImGui::Text(
                "Block Count: %llu",
                static_cast<unsigned long long>(
                    world.GetBlockCount()
                )
            );

            if (
                ImGui::Button(
                    "Regenerate World"
                )
            )
            {
                world.Generate();
            }

            ImGui::Separator();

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