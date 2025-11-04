#include "raylib.h"
#include <math.h>
#include <stdbool.h>

//==================================================struct list=================================================================
typedef struct {
    Vector2 position;
    Vector2 velocity;
    float rotation;
    float radius;
    bool active;
    int hp;
} Ship;

typedef struct {
    Vector2 position;
    Vector2 velocity;
    float radius;
    bool active;
} Bullet;

typedef struct {
    Vector2 position;
    Vector2 velocity;
    float radius;
    float rotation;
    bool active;
    bool bouncing;
} Asteroid;

//===============================================function list=====================================================================
Ship InitShip(void);
void DrawShip(Ship ship);

void InitAsteroids(Asteroid asteroids[], int count);
void UpdateAsteroids(Asteroid asteroids[], int count);
void DrawAsteroids(Asteroid asteroids[], int count);
void DrawHealthbar(Vector2 shipPos,int playerHP);

void InitBullets(Bullet bullets[], int count);
void UpdateBullets(Bullet bullets[], int count);
void DrawBullets(Bullet bullets[], int count);
void AutoShoot(Bullet bullets[], Ship ship, float *bulletTimer, float bulletDelay);

/*void checkCollisions(Ship* ship, Bullet bullets[], Asteroid asteroids[], int maxBullets, int maxAsteroids);*/
void checkAstbullCollision(Bullet bullets[], int maxbullets, Asteroid asteroid[], int maxasteriod, int *score);
void checkShipAstCollision(Ship *ship, Asteroid asteroid[], int maxasteroid, int *playerHP);


//==============================================Unidentified====================================================================

void healthbar();
void Menu();
//==============================================screen size======================================================================
const int screenWidth = 600;
const int screenHeight = 900;

//============================================Play zone size=======================================================================
#define MIN_X 25
#define MAX_X 575
#define MIN_Y 650
#define MAX_Y 860

    //asteriods
#define MAX_ASTEROIDS 25
    //bullets
#define MAX_BULLETS 20

    //number systems
int score = 0;
int playerHP = 50;

    //temporary clamp ("raymath.h") not working
float tempoClamp(float value, float min, float max){
    if (value < min) return min;
    else if (value > max) return max;
    else return value;
}
/*================NOTE==================================================================================|Issue-Faced|=========================================================
-Collision                                                                        - Program that handles the moveent limit of player is not working when "typedef struct" is 
-Menu screen = Pause                                                                added       Fix: used clamp (still have issue)
-Healthbar                                                                        - Clamp has also an issue where raymath.h cant be defined 
-Score (Points system)                                                              ( Premake file or raylib installed file)    Fix: Created clamp function ln 62
-Add buttons                                                                      - Asteroids got stuck above the spawn area due to bounce featured applied 
- Enhance design (Bgvisuals, effect visuals, sound efx)                            ( some bounces below, some spawns below) 
- Enemy spaceship shooting (doesnt apply asteroid movement)                       Fix: added RNG bounce value , relocated spawn area, makes asteroid not bounce 90 degrees
- Buffs / Powerups (Health regen or health up or shield etc)                      - Asteroids not spawning after colliding with bullets



*/
int main(void){
    InitWindow(screenWidth, screenHeight, "BSIT 1A : SPACE SHOOTER GAME (ON WORK)");
    SetTargetFPS(60);

    Ship ship = InitShip();
    float speed = 6.0f;

    //variable indicator

    Asteroid asteroids[MAX_ASTEROIDS]; 
    InitAsteroids(asteroids, MAX_ASTEROIDS);

    float bulletTimer = 0;       // forr automatic shooting
    float bulletDelay = 0.1f;    // delay between bullets (in secs)

    Bullet bullets[MAX_BULLETS];
    InitBullets(bullets, MAX_BULLETS);

    while (!WindowShouldClose())
    {
//=====================================input=================================================================================
                //WASD
        if (IsKeyDown(KEY_D)) ship.position.x += speed;
        if (IsKeyDown(KEY_A)) ship.position.x -= speed;
        if (IsKeyDown(KEY_S)) ship.position.y += speed;
        if (IsKeyDown(KEY_W)) ship.position.y -= speed;
                //limiter
        ship.position.x = tempoClamp(ship.position.x, MIN_X, MAX_X);
        ship.position.y = tempoClamp(ship.position.y, MIN_Y, MAX_Y);


//======================================update==================================================================================

        AutoShoot(bullets, ship, &bulletTimer, bulletDelay);  // automatic shooting
        UpdateBullets(bullets, MAX_BULLETS);                  // bullets movement per frames
        UpdateAsteroids(asteroids, MAX_ASTEROIDS);             // Asteroids movement per frames

        checkAstbullCollision(bullets, MAX_BULLETS, asteroids, MAX_ASTEROIDS, &score ); //Collision for bullet to asteroid

        
        //  checkShipAstCollision(&ship, asteroids, MAX_ASTEROIDS, &playerHP);//Collision for Ship to asteroid
//=======================================draw===================================================================================
        BeginDrawing();
        ClearBackground(BLACK);

        DrawText("Space Shooter game Project", 225, 880, 10, RAYWHITE);
        DrawText("Planned border line", 250, 630, 10, RAYWHITE); //300, 680, -- : player borderline

        DrawText("Score:", 285, 50, 10, WHITE);         //Temporary SCORE placement
        DrawText(TextFormat("%d", score), 280, 65, 50, WHITE);

        DrawHealthbar(ship.position ,playerHP);

        DrawShip(ship);
        DrawBullets(bullets, MAX_BULLETS);
        DrawAsteroids(asteroids, MAX_ASTEROIDS);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}


void AutoShoot(Bullet bullets[], Ship ship, float *bulletTimer, float bulletDelay){
    *bulletTimer += GetFrameTime();   // bullet frame time

    if (*bulletTimer >= bulletDelay){
        *bulletTimer = 0; // reset timer

        for (int i = 0; i < MAX_BULLETS; i++){
            if (!bullets[i].active){
                bullets[i].active = true;
                bullets[i].position = (Vector2){ ship.position.x, ship.position.y - 25 };
                bullets[i].velocity = (Vector2){ 0, -8 };
                break;
            }
        }
    }
}

void DrawShip(Ship ship){
    Vector2 p1 = { ship.position.x, ship.position.y - 20 };   // top point
    Vector2 p2 = { ship.position.x - 20, ship.position.y + 20 }; // bottom point left
    Vector2 p3 = { ship.position.x + 20, ship.position.y + 20 }; // bottom point right

    Vector2 p11 = { ship.position.x, ship.position.y - 23 };   // top outer
    Vector2 p22 = { ship.position.x - 23, ship.position.y + 23 }; // bottom point left outer
    Vector2 p33 = { ship.position.x + 23, ship.position.y + 23 }; // bottom point right outer

    DrawTriangleLines(p1, p2, p3, WHITE);
    DrawTriangleLines(p11, p22, p33, WHITE); //outer
}

void DrawAsteroids(Asteroid asteroids[], int count){
    // Loop through all asteroids in the array
    for (int i = 0; i < count; i++){
        // If the asteroid is NOT active, skip it and move to the next one
        if (!asteroids[i].active) continue;

        // Draw the outline of the asteroid as a circle
        // (convert the position to int because DrawCircleLines needs integers)
        DrawCircleLines(
            (int)asteroids[i].position.x,
            (int)asteroids[i].position.y,
            asteroids[i].radius,
            WHITE
        );
    }
}

void DrawBullets(Bullet bullets[], int count){
    for (int i = 0; i < count; i++){
        if (!bullets[i].active) continue;

        DrawCircle(
            (int)bullets[i].position.x, 
            (int)bullets[i].position.y, 
            3, 
            YELLOW);
    }
}

void DrawHealthbar(Vector2 shipPos,int playerHP){
    float hpbarW = 50;
    float hpbarH = 10;     //Health Bar size 
    float shipPosCon = 30;     //location connects hp bar to ship

    DrawRectangle (shipPos.x - hpbarW/2, shipPos.y + shipPosCon, (playerHP * hpbarW) / 100, hpbarH, RED);
    DrawRectangleLines(shipPos.x -hpbarW/2,shipPos.y + shipPosCon, hpbarW, hpbarH, WHITE);
}

Ship InitShip(void){
    Ship ship = {0};
    ship.position = (Vector2){300, 850};        //position at the middle of the playarea
    ship.velocity = (Vector2){0, 0};    //steady on launch
    ship.rotation = 0;      //steady on launch
    ship.radius = 20.0f;    // Hitbox radius
    ship.active = true;
    return ship;
}


void InitBullets(Bullet bullets[], int count){
    for (int i = 0; i < count; i++){
        bullets[i].active = false;
        bullets[i].position = (Vector2){0, 0};  
        bullets[i].velocity = (Vector2){0, 0};  //bullet speed
    }
}

void InitAsteroids(Asteroid asteroids[], int count){
    for (int i = 0; i < count; i++){
        asteroids[i].active = true;
        asteroids[i].radius = GetRandomValue(15, 30);   //random sizes
        asteroids[i].bouncing = (GetRandomValue(0, 1) == 1);   //50:50 bouncing or falling

        if (asteroids[i].bouncing){
            //bouncing asteroids start inside screen area
            asteroids[i].position = (Vector2){ GetRandomValue(20, screenWidth - 20), GetRandomValue(100, 600) };
            asteroids[i].velocity = (Vector2){ GetRandomValue(-4, 4), GetRandomValue(-4, 4) };
        }
        else{
            //normal asteroids start above screen
            asteroids[i].position = (Vector2){ GetRandomValue(20, screenWidth - 20), GetRandomValue(-200, 0) };
            asteroids[i].velocity = (Vector2){ GetRandomValue(-2, 2), GetRandomValue(2, 4) };
        }
    }
}

void UpdateBullets(Bullet bullets[], int count){
    for (int i = 0; i < count; i++){
        if (!bullets[i].active) continue;
        //movement overtime
        bullets[i].position.x += bullets[i].velocity.x;
        bullets[i].position.y += bullets[i].velocity.y; 

        // deactivate bullet if it goes off screen
        if (bullets[i].position.y < 0){
            bullets[i].active = false;
        }
    }
}
void UpdateAsteroids(Asteroid asteroids[], int count){
    for (int i = 0; i < count; i++){

        //========================respawn inactive asteroid===============================
        if (!asteroids[i].active){
            asteroids[i].position.x = GetRandomValue(20, screenWidth - 20);     // random X spawn
            asteroids[i].position.y = GetRandomValue(-150, -20);                // spawn above screen
            asteroids[i].radius = GetRandomValue(15, 30);                       // random size
            asteroids[i].bouncing = (GetRandomValue(0, 1) == 1);                // random behavior

            if (asteroids[i].bouncing){
                asteroids[i].velocity = (Vector2){ GetRandomValue(-4, 4), GetRandomValue(2, 5) };  // bounce asteroid
            }
            else{
                asteroids[i].velocity = (Vector2){ GetRandomValue(-3, 3), GetRandomValue(2, 5) };  // normal fall asteroid
            }

            asteroids[i].active = true;     // reactivate for next update
            continue;                       // skip rest of update this frame
        }

        //==========================skip inactive asteroid===============================
        if (!asteroids[i].active) continue;  

        //==============================movement=========================================
        asteroids[i].position.x += asteroids[i].velocity.x;
        asteroids[i].position.y += asteroids[i].velocity.y;

        //======================bouncing type asteroid===================================
        if (asteroids[i].bouncing){
            asteroids[i].velocity.y += 0.05f; // add slight gravity

            //===========================left wall bounce================================
            if (asteroids[i].position.x - asteroids[i].radius < 0){
                asteroids[i].position.x = asteroids[i].radius;
                asteroids[i].velocity.x *= -1;
            }

            //===========================right wall bounce===============================
            if (asteroids[i].position.x + asteroids[i].radius > screenWidth){
                asteroids[i].position.x = screenWidth - asteroids[i].radius;
                asteroids[i].velocity.x *= -1;
            }

            //===========================top wall bounce=================================
            if (asteroids[i].position.y - asteroids[i].radius < 0){
                asteroids[i].position.y = asteroids[i].radius;
                asteroids[i].velocity.y *= -1;
            }

            //======================bottom screen reset==================================
            if (asteroids[i].position.y - asteroids[i].radius > screenHeight){
                asteroids[i].position.x = GetRandomValue(20, screenWidth - 20);
                asteroids[i].position.y = GetRandomValue(-150, -20);
                asteroids[i].velocity.x = GetRandomValue(-3, 3);
                asteroids[i].velocity.y = GetRandomValue(2, 5);
            }

            //========================random drift movement===============================
            asteroids[i].velocity.x += GetRandomValue(-1, 1) * 0.1f;
            asteroids[i].velocity.y += GetRandomValue(-1, 1) * 0.1f;

            //========================limit asteroid speed================================
            if (asteroids[i].velocity.x > 5)  asteroids[i].velocity.x = 5;
            if (asteroids[i].velocity.x < -5) asteroids[i].velocity.x = -5;
            if (asteroids[i].velocity.y > 5)  asteroids[i].velocity.y = 5;
            if (asteroids[i].velocity.y < -5) asteroids[i].velocity.y = -5;
        }

        //======================normal falling asteroid==================================
        else{
            if (asteroids[i].position.y - asteroids[i].radius > screenHeight){
                asteroids[i].position.x = GetRandomValue(20, screenWidth - 20);
                asteroids[i].position.y = GetRandomValue(-150, -20);
                asteroids[i].velocity.x = GetRandomValue(-3, 3);
                asteroids[i].velocity.y = GetRandomValue(2, 5);
            }
        }
    }
}


void checkAstbullCollision(Bullet bullets[], int maxbullets, Asteroid asteroid[], int maxasteriod, int *score){
    for(int i = 0; i < maxbullets; i++){
        if (!bullets[i].active) continue;    // skip if bullet is inactive

        for(int o = 0; o < maxasteriod; o++){
            if(!asteroid[o].active) continue;    // skip inactive asteroids

            //==============================collision check==============================
            float bx = bullets[i].position.x - asteroid[o].position.x;
            float by = bullets[i].position.y - asteroid[o].position.y;

            float distance = sqrtf(bx * bx + by * by);   // distance formula
            float Rsum = 3 + asteroid[o].radius;          // bullet radius (3) + asteroid radius

            //============================if hit detected=================================
            if (distance < Rsum){
                bullets[i].active = false;     // deactivate bullet after hit
                (*score)++;                    // add score point

                asteroid[o].active = false;
                //=======================asteroid instant respawn=========================
                asteroid[o].position.x = GetRandomValue(20, screenWidth - 20);   // random X
                asteroid[o].position.y = GetRandomValue(-150, -20);              // above screen spawn
                asteroid[o].radius = GetRandomValue(15, 30);                     // random size
                asteroid[o].bouncing = (GetRandomValue(0, 1) == 1);              // random behavior

                if (asteroid[o].bouncing){
                    asteroid[o].velocity = (Vector2){ GetRandomValue(-4, 4), GetRandomValue(2, 5) };  // bouncing asteroid speed
                }
                else{
                    asteroid[o].velocity = (Vector2){ GetRandomValue(-3, 3), GetRandomValue(2, 5) };  // normal asteroid speed
                }

                asteroid[o].active = true;     // keep it active for next loop
                break;                         // stop checking this bullet for other asteroids
            }
        }
    }
}



void checkShipAstCollision(Ship *ship, Asteroid asteroids[], int maxasteroid, int *playerHP){


}

    


