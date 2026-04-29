@echo off
echo Building Pokemon Emerald Terminal...

set FILES=main.cpp ^
    engine/core/game.cpp ^
    engine/core/input.cpp ^
    engine/render/renderer.cpp ^
    engine/platform/console.cpp ^
    game/screens/title_screen.cpp ^
    game/world/overworld_screen.cpp

g++ -O2 -std=c++17 %FILES% -o pokemon.exe -luser32 -lgdi32

if %ERRORLEVEL% EQU 0 (
    echo Build successful! Run pokemon.exe to play.
) else (
    echo Build failed.
)
