#include <iostream>
#include <raylib.h>
#include <deque>
#include <raymath.h>
#include <string>

using namespace std;

Color background = {45, 30, 25, 255};
Color darkBrown = {60, 40, 30, 150};
Color royalPurple = {120, 60, 200, 255};
Color goldAccent = {255, 215, 0, 255};
Color emeraldGreen = {0, 255, 127, 255};
Color rubyRed = {255, 69, 0, 255};
Color softBronze = {205, 127, 50, 255};
Color lightTeal = {0, 206, 209, 255};
Color oldCopper = {184, 115, 51, 255};
Color darkTaupe = {72, 60, 50, 255};
Color dirtBrown = {139, 69, 19, 255};
Color sandyBeige = {244, 164, 96, 255};

const char *gameOverTitle;
int cellSize = 30;
int cellCount = 25;
int offset = 75;
int points = 0;
int countdown = 60;
int frameCounter = 0;
int bestScore = 0;
int selectedMode = 3;
float spawnInterval = 1.7f;
float fallSpeed = 7.0f;
float cartSpeed = 7.0f;
bool gameOverSoundPlayed = false;
bool backgroundSoundPlaying = false;
bool restartScreen = false;
bool modePickScreen = false;
bool isPaused = false;
bool gameStarted = false;
Texture2D selectedTexture;
bool showTexture = false;
bool timeoutSoundPlayed = false;

double lastUpdateTime = 0.0;

void StartGame(int mode, Sound buttonSound, Sound backGroundSound, Texture2D modeRect)
{
    StopSound(buttonSound);
    PlaySound(buttonSound);
    timeoutSoundPlayed = false;

    if (!backgroundSoundPlaying)
    {
        PlaySound(backGroundSound);
        backgroundSoundPlaying = true;
    }

    points = 0;
    frameCounter = 0;
    gameStarted = true;
    isPaused = false;

    if (mode == 1) // easy
    {
        countdown = 60;
        selectedMode = 1;
        fallSpeed = 5.0f;
        spawnInterval = 1.0f;
        cartSpeed = 6.0f;
        selectedTexture = modeRect;
        showTexture = true;
    }
    else if (mode == 2) // medium
    {
        countdown = 60;
        selectedMode = 2;
        fallSpeed = 8.0f;
        spawnInterval = 0.7f;
        cartSpeed = 7.0f;
        selectedTexture = modeRect;
        showTexture = true;
    }
    else if (mode == 3) // hard
    {
        countdown = 30;
        selectedMode = 3;
        fallSpeed = 9.0f;
        spawnInterval = 0.4f;
        cartSpeed = 11.0f;
        selectedTexture = modeRect;
        showTexture = true;
    }
}

bool eventTriggered(double interval)
{
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

class Resources
{
public:
    Texture2D diamond, gold, silver, iron, bronze, coal, emerald, ruby, bomb, poisonCrystal, rock;

    Resources()
    {
        Image img;

        img = LoadImage("Resources/diamond.png");
        diamond = LoadTextureFromImage(img);
        UnloadImage(img);

        img = LoadImage("Resources/gold.png");
        gold = LoadTextureFromImage(img);
        UnloadImage(img);

        img = LoadImage("Resources/silver.png");
        silver = LoadTextureFromImage(img);
        UnloadImage(img);

        img = LoadImage("Resources/iron.png");
        iron = LoadTextureFromImage(img);
        UnloadImage(img);

        img = LoadImage("Resources/bronze.png");
        bronze = LoadTextureFromImage(img);
        UnloadImage(img);

        img = LoadImage("Resources/coal.png");
        coal = LoadTextureFromImage(img);
        UnloadImage(img);

        img = LoadImage("Resources/emerald.png");
        emerald = LoadTextureFromImage(img);
        UnloadImage(img);

        img = LoadImage("Resources/ruby.png");
        ruby = LoadTextureFromImage(img);
        UnloadImage(img);

        img = LoadImage("Resources/bomb.png");
        bomb = LoadTextureFromImage(img);
        UnloadImage(img);

        img = LoadImage("Resources/poisonCrystal.png");
        poisonCrystal = LoadTextureFromImage(img);
        UnloadImage(img);

        img = LoadImage("Resources/rock.png");
        rock = LoadTextureFromImage(img);
        UnloadImage(img);
    }

    ~Resources()
    {
        UnloadTexture(diamond);
        UnloadTexture(gold);
        UnloadTexture(silver);
        UnloadTexture(iron);
        UnloadTexture(bronze);
        UnloadTexture(coal);
        UnloadTexture(emerald);
        UnloadTexture(ruby);
        UnloadTexture(bomb);
        UnloadTexture(poisonCrystal);
        UnloadTexture(rock);
    }
};

class FallingResource
{
public:
    Vector2 position;
    Texture2D texture;
    float speed = 7.0f;

    FallingResource(const Resources &resources)
    {
        position.x = GetRandomValue(2, cellCount - 3) * cellSize;
        position.y = -cellSize;

        int chance = GetRandomValue(1, 100);
        if (chance <= 15)
        {
            texture = resources.bomb;
        }
        else if (chance <= 20)
        {
            texture = resources.poisonCrystal;
        }
        else if (chance <= 30)
        {
            texture = resources.rock;
        }
        else if (chance <= 40)
        {
            texture = resources.coal;
        }

        else if (chance <= 50)
        {
            texture = resources.bronze;
        }
        else if (chance <= 60)
        {
            texture = resources.iron;
        }
        else if (chance <= 70)
        {
            texture = resources.silver;
        }

        else if (chance <= 80)
        {
            texture = resources.gold;
        }

        else if (chance <= 88)
        {
            texture = resources.emerald;
        }

        else if (chance <= 95)
        {
            texture = resources.ruby;
        }
        else
        {
            texture = resources.diamond;
        }
    }

    void Draw() const
    {
        DrawTextureEx(texture, {position.x + offset, position.y + offset}, 0, 0.13f, WHITE);
    }

    void Update()
    {
        position.y += speed;
    }

    bool IsOffScreen() const
    {
        return position.y > cellSize * cellCount + offset;
    }
};

class MineCart
{
public:
    Vector2 position = {0, 0};
    Texture2D texture;

    MineCart()
    {
        Image img = LoadImage("Graphics/mineCart.png");
        texture = LoadTextureFromImage(img);
        UnloadImage(img);

        position = {
            (float)(cellSize * cellCount) / 2 - (texture.width * 0.18f) / 2 + offset,
            (float)(cellSize * cellCount) + offset - (texture.height * 0.18f) - 7};
    }

    ~MineCart()
    {
        UnloadTexture(texture);
    }

    void Draw()
    {
        DrawTextureEx(texture, position, 0, 0.18f, WHITE);
    }
};

int main()
{
    cout << "Starting application..." << endl;
    InitWindow(cellSize * cellCount + 2 * offset, cellSize * cellCount + 2 * offset, "Catch or Kaboom");
    SetTargetFPS(60);

    MineCart cart;
    Resources resources;

    InitAudioDevice();
    Sound backGroundSound = LoadSound("Sounds/backgroundSound.mp3");
    Sound gameOverSound = LoadSound("Sounds/gameOver.mp3");
    Sound buttonSound = LoadSound("Sounds/buttonClick.mp3");
    Sound timeoutSound = LoadSound("Sounds/timeout.mp3");
    Sound collectSound = LoadSound("Sounds/collectSound.mp3");

    Texture2D outterBackground;
    Image outImg = LoadImage("Graphics/outterCave.png");
    outterBackground = LoadTextureFromImage(outImg);
    UnloadImage(outImg);

    Texture2D pauseButton;
    Image pauseImg = LoadImage("Graphics/pauseButton.png");
    pauseButton = LoadTextureFromImage(pauseImg);
    UnloadImage(pauseImg);

    Texture2D restartButton;
    Image restartImg = LoadImage("Graphics/restartButton.png");
    restartButton = LoadTextureFromImage(restartImg);
    UnloadImage(restartImg);

    Texture2D miniCave;
    Image miniCaveImg = LoadImage("Graphics/miniCave.png");
    miniCave = LoadTextureFromImage(miniCaveImg);
    UnloadImage(miniCaveImg);

    Texture2D gameBackground;
    Image img = LoadImage("Graphics/cave.png");
    gameBackground = LoadTextureFromImage(img);
    UnloadImage(img);

    Texture2D easyMode;
    Image easyImg = LoadImage("Graphics/easyMode.png");
    easyMode = LoadTextureFromImage(easyImg);
    UnloadImage(easyImg);

    Texture2D hardMode;
    Image hardImg = LoadImage("Graphics/hardMode.png");
    hardMode = LoadTextureFromImage(hardImg);
    UnloadImage(hardImg);

    Texture2D mediumMode;
    Image mediumImg = LoadImage("Graphics/mediumMode.png");
    mediumMode = LoadTextureFromImage(mediumImg);
    UnloadImage(mediumImg);

    Texture mediumRect;
    Image mediumRectImg = LoadImage("Graphics/mediumRect.png");
    mediumRect = LoadTextureFromImage(mediumRectImg);
    UnloadImage(mediumRectImg);

    Texture easyRect;
    Image easyRectImg = LoadImage("Graphics/easyRect.png");
    easyRect = LoadTextureFromImage(easyRectImg);
    UnloadImage(easyRectImg);

    Texture hardRect;
    Image hardRectImg = LoadImage("Graphics/hardRect.png");
    hardRect = LoadTextureFromImage(mediumRectImg);
    UnloadImage(hardRectImg);

    deque<FallingResource> fallingResources;

    while (!WindowShouldClose())
    {
        if (gameStarted && !IsSoundPlaying(backGroundSound))
            PlaySound(backGroundSound);

        if (!isPaused && gameStarted)
        {
            // Timer update when game is running
            frameCounter++;
            if (frameCounter >= 60)
            {
                frameCounter = 0;
                if (countdown > 0)
                    countdown--;

                if (countdown <= 3 && countdown > 0 && !timeoutSoundPlayed)
                {
                    PlaySound(timeoutSound);
                    timeoutSoundPlayed = true;
                }
            }

            if (IsKeyDown(KEY_RIGHT) && cart.position.x + cart.texture.width * 0.18f < cellSize * cellCount + offset - 30)
            {
                cart.position.x += cartSpeed;
            }
            if (IsKeyDown(KEY_LEFT) && cart.position.x > offset + 55)
            {
                cart.position.x -= cartSpeed;
            }

            if (eventTriggered(spawnInterval))
            {
                FallingResource newResource(resources);
                newResource.speed = fallSpeed;
                fallingResources.push_back(newResource);
            }

            for (auto &resource : fallingResources)
            {
                resource.Update();
            }
        }

        if (countdown <= 0)
        {
            countdown = 0;
            isPaused = true;
        }

        if (isPaused && IsKeyPressed(KEY_ENTER))
        {
            StopSound(gameOverSound);
            isPaused = false;
            if (points > bestScore)
            {
                bestScore = points;
            }
            points = 0;
            if (selectedMode == 1)
                countdown = 60;
            else if (selectedMode == 2)
                countdown = 60;
            else if (selectedMode == 3)
                countdown = 30;
            frameCounter = 0;
            fallingResources.clear();
            cart.position.x = (float)(cellSize * cellCount) / 2 - (cart.texture.width * 0.18f) / 2 + offset;

            gameOverSoundPlayed = false;
            timeoutSoundPlayed = false;
        }

        if (!fallingResources.empty() && fallingResources.front().IsOffScreen())
        {
            fallingResources.pop_front();
        }

        for (auto it = fallingResources.begin(); it != fallingResources.end();)
        {
            Rectangle resourceRect = {
                it->position.x + offset + 5,
                it->position.y + offset + 10,
                (float)it->texture.width * 0.10f,
                (float)it->texture.height * 0.10f};

            Rectangle cartRect = {
                cart.position.x + 20,
                cart.position.y + 23,
                (float)cart.texture.width * 0.12f,
                (float)cart.texture.height * 0.07f};

            if (CheckCollisionRecs(resourceRect, cartRect))
            {
                if (it->texture.id == resources.bomb.id)
                {
                    points = max(points - 20, 0);
                }
                else if (it->texture.id == resources.poisonCrystal.id)
                {
                    points = max(points - 10, 0);
                }
                else if (it->texture.id == resources.rock.id)
                {
                    points += 0;
                }
                else if (it->texture.id == resources.coal.id)
                {
                    points += 2;
                }
                else if (it->texture.id == resources.bronze.id)
                {
                    points += 3;
                }
                else if (it->texture.id == resources.iron.id)
                {
                    points += 4;
                }
                else if (it->texture.id == resources.silver.id)
                {
                    points += 7;
                }
                else if (it->texture.id == resources.gold.id)
                {
                    points += 10;
                }
                else if (it->texture.id == resources.emerald.id)
                {
                    points += 12;
                }
                else if (it->texture.id == resources.ruby.id)
                {
                    points += 12;
                }
                else if (it->texture.id == resources.diamond.id)
                {
                    points += 15;
                }

                if (points < 0)
                    points = 0;

                if (points >= 400)
                {
                    gameOverTitle = "The Eternal Miner";
                }
                else if (points >= 375)
                {
                    gameOverTitle = "Apex Diamond Hunter";
                }
                else if (points >= 350)
                {
                    gameOverTitle = "Crystal King";
                }
                else if (points >= 325)
                {
                    gameOverTitle = "Legendary Vein Seeker";
                }
                else if (points >= 300)
                {
                    gameOverTitle = "Platinum Prospector";
                }
                else if (points >= 275)
                {
                    gameOverTitle = "Master Cart Rider";
                }
                else if (points >= 250)
                {
                    gameOverTitle = "Elite Ore Hoarder";
                }
                else if (points >= 225)
                {
                    gameOverTitle = "The Unbreakable";
                }
                else if (points >= 200)
                {
                    gameOverTitle = "Gemstone Scavenger";
                }
                else if (points >= 175)
                {
                    gameOverTitle = "Golden Hauler";
                }
                else if (points >= 150)
                {
                    gameOverTitle = "Resource Expert";
                }
                else if (points >= 125)
                {
                    gameOverTitle = "Deep Shaft Explorer";
                }
                else if (points >= 100)
                {
                    gameOverTitle = "Iron Fist Collector";
                }
                else if (points >= 75)
                {
                    gameOverTitle = "Bronze Specialist";
                }
                else if (points >= 50)
                {
                    gameOverTitle = "Coal Catcher";
                }
                else if (points >= 25)
                {
                    gameOverTitle = "Beginner Pick";
                }
                else
                {
                    gameOverTitle = "Rock Hunter";
                }

                PlaySound(collectSound);
                DrawTextureEx(it->texture, {it->position.x + offset, it->position.y + offset}, 0, 0.13f, WHITE);
                it = fallingResources.erase(it);
            }
            else if (it->IsOffScreen())
            {
                it = fallingResources.erase(it);
            }
            else
            {
                ++it;
            }
        }

        BeginDrawing();
        ClearBackground(background);

        int startX = offset;
        int startY = offset;

        int contentSize = cellSize * cellCount;

        DrawTexturePro(
            gameBackground,
            {0.0f, 0.0f, (float)gameBackground.width, (float)gameBackground.height},
            {(float)startX, (float)startY, (float)contentSize, (float)contentSize},
            {0, 0}, 0.0f, WHITE);

        BeginScissorMode(offset, offset, cellSize * cellCount, cellSize * cellCount);

        for (const auto &resource : fallingResources)
        {
            resource.Draw();
        }

        EndScissorMode();

        cart.Draw();

        DrawTexturePro(
            outterBackground,
            {0.0f, 0.0f, (float)outterBackground.width, (float)outterBackground.height},
            {0.0f, 0.0f, (float)(cellSize * cellCount + 2 * offset), (float)(cellSize * cellCount + 2 * offset)},
            {0, 0}, 0.0f, WHITE);

        if (showTexture)
        {
            float x = float(GetScreenWidth()) / 2 - (selectedTexture.width * 0.47f) / 2;
            DrawTextureEx(selectedTexture, {x, 25}, 0.0f, 0.47f, WHITE);
        }

        DrawText("Catch It or Kaboom!", offset - 25, offset - 30, 24, oldCopper);
        DrawText(TextFormat("Points: %d", points), cellSize * cellCount + offset - 110, offset - 28, 24, oldCopper);
        DrawText(TextFormat("Time Left: %d", countdown), offset - 25, cellSize * cellCount + offset + 10, 22, emeraldGreen);
        DrawText(TextFormat("Best Score: %d", bestScore), cellSize * cellCount + offset - 135, cellSize * cellCount + offset + 10, 22, lightTeal);

        DrawTextureEx(miniCave, {(float)cellCount * (float)cellSize + 28, ((float)cellCount * (float)cellSize - 20) / 2 - 5}, 0.0f, 0.29f, WHITE);
        DrawTextureEx(pauseButton, {(float)cellCount * (float)cellSize + (float)offset - 14, ((float)cellCount * (float)cellSize) / 2 + 22}, 0.0f, 0.15f, WHITE);
        DrawText("Press T", (float)cellCount * (float)cellSize + 70, ((float)cellCount * (float)cellSize) / 2 + 110, 16, oldCopper);

        DrawTextureEx(miniCave, {(float)cellCount - 39, ((float)cellCount * (float)cellSize - 20) / 2 - 5}, 0.0f, 0.29f, WHITE);
        DrawTextureEx(restartButton, {(float)cellCount - 7, ((float)cellCount * (float)cellSize) / 2 + 22}, 0.0f, 0.15f, WHITE);
        DrawText("Press R", (float)cellCount, ((float)cellCount * (float)cellSize) / 2 + 110, 16, oldCopper);

        if (!gameStarted)
        {
            isPaused = true;
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.7f));

            Rectangle box = {100, 75, 700, 750};
            DrawRectangleRounded(box, 0.4f, 10, Fade(darkBrown, 0.4f));
            DrawRectangleRoundedLines(box, 0.3f, 20, Fade(WHITE, 0.3f));

            DrawText("CATCH IT OR KABOOM!", 232, 142, 39, BLACK);
            DrawText("CATCH IT OR KABOOM!", 232, 140, 39, RED);
            DrawText("HOW TO PLAY", 365, 220, 26, goldAccent);

            int fontSize = 19;
            const char *instructions[] = {
                "Use LEFT and RIGHT arrow keys",
                "Catch valuable resources to earn points",
                "Avoid bombs and poison crystals",
                "You have 60 seconds to get the highest score",
                "Your best score will be displayed on the screen"};

            for (int i = 0; i < 5; ++i)
            {
                int textWidth = MeasureText(instructions[i], fontSize);
                DrawText(instructions[i], (box.width - textWidth) / 2 + 110, 280 + i * 38, fontSize, oldCopper);
            }

            DrawText("RESOURCE VALUES:", 330, 485, 26, SKYBLUE);

            const char *col1[] = {"Bomb = -20", "Coal = +2", "Silver = +7", "Ruby = +12"};
            const char *col2[] = {"Poison Crystal = -10", "Bronze = +3", "Emerald = +12", "Diamond = +15"};
            const char *col3[] = {"Rock = 0", "Iron = +4", "Gold = +10", ""};

            int startY = 540;
            int colX1 = 190; // adjust for left alignment
            int colX2 = 370; // adjust for middle
            int colX3 = 620; // adjust for right side

            for (int i = 0; i < 4; i++)
            {
                DrawText(col1[i], colX1, startY + i * 25, 20, oldCopper);
                DrawText(col2[i], colX2, startY + i * 25, 20, oldCopper);
                DrawText(col3[i], colX3, startY + i * 25, 20, oldCopper);
            }

            /*DrawText(" Bomb = -20  |  Poison Crystal = -10  | Rock = 0", 210, 620, 20, WHITE);
            DrawText(" Coal = +2   |      Bronze = +3       | Iron = +4", 250, 640, 20, WHITE);
            DrawText(" Silver = +7 |       Gold = +10       | Emerald = +12", 230, 660, 20, WHITE);
            DrawText("           Ruby = +12   |    Diamond = +15           ", 300, 680, 20, WHITE);*/

            DrawTextureEx(easyMode, {box.width * 0.23f + easyMode.width * 0.1f, 650}, 0.0f, 0.3f, WHITE);
            DrawText("Press E", box.width * 0.297f + easyMode.width * 0.1f, 780, 15, oldCopper);
            DrawTextureEx(mediumMode, {(box.width + hardMode.width * 0.12f) / 2, 650}, 0.0f, 0.3f, WHITE);
            DrawText("Press M", (box.width + hardMode.width * 0.093f) / 2 + mediumMode.width * 0.1f, 780, 15, oldCopper);
            DrawTextureEx(hardMode, {box.width * 0.71f + hardMode.width * 0.1f, 650}, 0.0f, 0.3f, WHITE);
            DrawText("Press H", box.width * 0.775f + hardMode.width * 0.1f, 780, 15, oldCopper);

            DrawText("v1.0 by Abdullah", 10, GetScreenHeight() - 30, 18, GRAY);

            if (IsKeyPressed(KEY_E))
            {
                StartGame(1, buttonSound, backGroundSound, easyRect);
            }
            else if (IsKeyPressed(KEY_M))
            {
                StartGame(2, buttonSound, backGroundSound, mediumRect);
            }
            else if (IsKeyPressed(KEY_H))
            {
                StartGame(3, buttonSound, backGroundSound, hardRect);
            }
        }

        if (IsKeyPressed(KEY_P))
        {
            PlaySound(buttonSound);
            isPaused = true;
        }

        if (isPaused && gameStarted && countdown > 0 && !restartScreen && !modePickScreen)
        {
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
            Rectangle box = {200, 200, 500, 400};
            DrawRectangleRounded(box, 0.4f, 10, Fade(darkBrown, 0.3f));
            DrawRectangleRoundedLines(box, 0.3f, 20, Fade(DARKBROWN, 0.4f));
            DrawText("GAME PAUSED", 280, 290, 47, dirtBrown);
            Rectangle resumeBox = {250, 400, 400, 50};
            Rectangle backToMenuBox = {250, 500, 400, 50};
            int resumeTextWidth = MeasureText("Press R to Resume", 25);
            int menuTextWidth = MeasureText("Press BACKSPACE for Menu", 25);
            DrawRectangleRounded(resumeBox, 0.5f, 10, Fade(darkBrown, 0.6f));
            DrawRectangleRoundedLines(resumeBox, 0.5f, 10, Fade(DARKBROWN, 0.4f));
            DrawText("Press R to Resume", (resumeBox.width + resumeTextWidth) / 2 + 13, 415, 25, oldCopper);
            DrawRectangleRounded(backToMenuBox, 0.5f, 10, Fade(darkBrown, 0.4f));
            DrawRectangleRoundedLines(backToMenuBox, 0.5f, 10, Fade(DARKBROWN, 0.4f));
            DrawText("Press BACKSPACE for Menu", (backToMenuBox.width - menuTextWidth) / 2 + 265, 515, 22, oldCopper);
            StopSound(backGroundSound);
            PauseSound(timeoutSound);
        }
        else if (!isPaused && gameStarted && countdown > 0)
        {
            if (!IsSoundPlaying(backGroundSound))
            {
                PlaySound(backGroundSound);
            }
        }

        if (IsKeyPressed(KEY_R) && isPaused && countdown > 0 && !restartScreen)
        {
            PlaySound(buttonSound);
            ResumeSound(timeoutSound);
            isPaused = false;
        }

        if (IsKeyPressed(KEY_BACKSPACE) && isPaused && countdown > 0)
        {
            PlaySound(buttonSound);
            isPaused = true;
            gameStarted = false;

            points = 0;
            bestScore = 0;
            countdown = 60;
            frameCounter = 0;
            fallingResources.clear();
            cart.position.x = (float)(cellSize * cellCount) / 2 - (cart.texture.width * 0.18f) / 2 + offset;
            StopSound(backGroundSound);
        }

        if (IsKeyPressed(KEY_T) && gameStarted && !restartScreen)
        {
            PlaySound(buttonSound);
            isPaused = true;      // pause game for confirmation
            restartScreen = true; // show restart screen
        }

        if (restartScreen && isPaused && gameStarted && countdown > 0)
        {
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
            Rectangle box = {200, 200, 500, 400};
            DrawRectangleRounded(box, 0.4f, 10, Fade(darkBrown, 0.3f));
            DrawRectangleRoundedLines(box, 0.3f, 20, Fade(DARKBROWN, 0.4f));
            DrawText("DO YOU WANT TO RESTART?", 270, 310, 25, dirtBrown);
            Rectangle resumeBox = {250, 400, 400, 50};
            Rectangle backToMenuBox = {250, 500, 400, 50};
            int resumeTextWidth = MeasureText("Press Y for YES", 25);
            int menuTextWidth = MeasureText("Press N for NO", 25);
            DrawRectangleRounded(resumeBox, 0.5f, 10, Fade(darkBrown, 0.6f));
            DrawRectangleRoundedLines(resumeBox, 0.5f, 10, Fade(DARKBROWN, 0.4f));
            DrawText("Press Y for YES", (resumeBox.width + resumeTextWidth) / 2 + 38, 415, 25, oldCopper);
            DrawRectangleRounded(backToMenuBox, 0.5f, 10, Fade(darkBrown, 0.4f));
            DrawRectangleRoundedLines(backToMenuBox, 0.5f, 10, Fade(DARKBROWN, 0.4f));
            DrawText("Press N for NO", (backToMenuBox.width + menuTextWidth) / 2 + 52, 515, 25, oldCopper);
            StopSound(backGroundSound);
            PauseSound(timeoutSound);
        }

        if (IsKeyPressed(KEY_Y) && restartScreen)
        {
            PlaySound(buttonSound);
            modePickScreen = true;
            restartScreen = false;
        }
        else if (IsKeyPressed(KEY_N) && restartScreen)
        {
            PlaySound(buttonSound);
            ResumeSound(timeoutSound);
            restartScreen = false;
            isPaused = false;
        }

        if (modePickScreen && !restartScreen && isPaused)
        {
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
            Rectangle box = {200, 200, 500, 400};
            DrawRectangleRounded(box, 0.4f, 10, Fade(darkBrown, 0.3f));
            DrawRectangleRoundedLines(box, 0.3f, 20, Fade(DARKBROWN, 0.4f));
            int modeTextLen = MeasureText("PICK A MODE", 30);
            DrawText("PICK A MODE", (box.width + modeTextLen) / 2 - 5, 310, 30, dirtBrown);
            DrawTextureEx(easyMode, {box.width * 0.4f + easyMode.width * 0.1f - 4, 380}, 0.0f, 0.3f, WHITE);
            DrawText("Press E", box.width * 0.4f + easyMode.width * 0.1f + 45 - 4, 515, 15, oldCopper);
            DrawTextureEx(mediumMode, {box.width * 0.6f + mediumMode.width * 0.1f + 25, 380}, 0.0f, 0.3f, WHITE);
            DrawText("Press M", box.width * 0.6f + mediumMode.width * 0.1f + 70, 515, 15, oldCopper);
            DrawTextureEx(hardMode, {box.width * 0.9f + hardMode.width * 0.1f + 3, 380}, 0.0f, 0.3f, WHITE);
            DrawText("Press H", box.width * 0.9f + hardMode.width * 0.1f + 48, 515, 15, oldCopper);
            StopSound(backGroundSound);
        }

        if (modePickScreen && isPaused)
        {
            if (IsKeyPressed(KEY_E))
            {
                StartGame(1, buttonSound, backGroundSound, easyRect);
                fallingResources.clear();
                points = 0;
                cart.position.x = (float)(cellSize * cellCount) / 2 - (cart.texture.width * 0.18f) / 2 + offset;
                modePickScreen = false;
                restartScreen = false;
            }
            else if (IsKeyPressed(KEY_M))
            {
                StartGame(2, buttonSound, backGroundSound, mediumRect);
                fallingResources.clear();
                points = 0;
                cart.position.x = (float)(cellSize * cellCount) / 2 - (cart.texture.width * 0.18f) / 2 + offset;
                modePickScreen = false;
                restartScreen = false;
            }
            else if (IsKeyPressed(KEY_H))
            {
                StartGame(3, buttonSound, backGroundSound, hardRect);
                fallingResources.clear();
                points = 0;
                cart.position.x = (float)(cellSize * cellCount) / 2 - (cart.texture.width * 0.18f) / 2 + offset;
                modePickScreen = false;
                restartScreen = false;
            }
        }

        if (isPaused && countdown == 0)
        {
            StopSound(backGroundSound);
            if (!gameOverSoundPlayed)
            {
                PlaySound(gameOverSound);
                gameOverSoundPlayed = true;
            }
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.7f));

            Rectangle box = {200, 200, 500, 400};
            DrawRectangleRounded(box, 0.4f, 10, Fade(darkBrown, 0.3f));
            DrawRectangleRoundedLines(box, 0.3f, 20, Fade(DARKBROWN, 0.4f));
            // DrawRectangleLines(200, 180, 400, 250, WHITE)

            DrawText("GAME OVER", 330, 290, 40, RED);
            float gameOverWidth = MeasureText(gameOverTitle, 30);
            DrawText(gameOverTitle, box.x + (box.width - gameOverWidth) / 2 + 5, 360, 30, oldCopper);
            DrawText(TextFormat("Your Score: %d", points), 350, 420, 25, oldCopper);
            DrawText("Press ENTER to Restart", 325, 480, 20, oldCopper);
        }
        EndDrawing();
    }

    UnloadTexture(gameBackground);
    UnloadTexture(outterBackground);
    UnloadTexture(pauseButton);
    UnloadTexture(restartButton);
    UnloadTexture(miniCave);
    UnloadTexture(easyMode);
    UnloadTexture(mediumMode);
    UnloadTexture(hardMode);
    UnloadTexture(mediumRect);
    UnloadTexture(easyRect);
    UnloadTexture(hardRect);
    UnloadSound(backGroundSound);
    UnloadSound(gameOverSound);
    UnloadSound(buttonSound);
    UnloadSound(timeoutSound);
    UnloadSound(collectSound);
    CloseAudioDevice();
    return 0;
}
