#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "config.h"

Adafruit_ST7789 tft(&SPI, PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RESET);

// --- Entrées (joystick et bouton) ---
constexpr int JOYSTICK_DEADZONE = 300;
constexpr int PRESSED_LEVEL = LOW;
constexpr unsigned long DEBOUNCE_MS = 30;

int joystickCenterX = 2048;

struct Button {
    int pin;
    int stableLevel;              // dernier niveau confirmé
    int lastRead;                 // dernière lecture brute
    unsigned long lastChangeMs;   // date du dernier mouvement du signal
};

Button selectButton = {PIN_JOYSTICK_SELECT, !PRESSED_LEVEL, !PRESSED_LEVEL, 0};

// Renvoie true une seule fois par appui, au moment où il est confirmé
static bool justPressed(Button& b) {
    int level = digitalRead(b.pin);
    if (level != b.lastRead) {
        b.lastRead     = level;
        b.lastChangeMs = millis();
    }
    if (millis() - b.lastChangeMs > DEBOUNCE_MS && level != b.stableLevel) {
        b.stableLevel = level;
        return level == PRESSED_LEVEL;
    }
    return false;
}

static void calibrateJoystick() {
    long sum = 0;
    for (int i = 0; i < 16; i++) {
        sum += analogRead(PIN_JOYSTICK_X);
        delay(2);
    }
    joystickCenterX = sum / 16;
}

// Convertit une lecture brute (0..4095) en valeur entre -1.0 et +1.0
static float normalizeJoystick(int raw, int center) {
    int offset = raw - center;
    if (abs(offset) < JOYSTICK_DEADZONE) {
        return 0.0f;
    }
    int range = (offset > 0) ? (4095 - center) : center;
    return constrain((float)offset / range, -1.0f, 1.0f);
}

// --- Données du jeu ---
enum class GameState { Title, Playing, GameOver };

struct Paddle {
    float x;
    float y;
};

struct Ball {
    float x;
    float y;
    float vx;    // vitesse en pixels par image
    float vy;
};

struct Game {
    GameState state;
    Paddle    paddle;
    Ball      ball;
    int       score;        // nombre de balles renvoyées
    int       lives;
    uint32_t  serveTimeMs;  // instant où la balle sera lancée
};

static Game game;

// --- Logique du jeu ---
static void movePaddle(Game& g, float joystickX) {
    g.paddle.x += joystickX * PADDLE_MAX_SPEED;
    g.paddle.x  = constrain(g.paddle.x, 0.0f, (float)(SCREEN_WIDTH - PADDLE_WIDTH));
}

// Vrai si le rectangle de la balle chevauche celui de la raquette
static bool ballTouchesPaddle(const Ball& b, const Paddle& p) {
    return b.x < p.x + PADDLE_WIDTH  && b.x + BALL_SIZE > p.x &&
           b.y < p.y + PADDLE_HEIGHT && b.y + BALL_SIZE > p.y;
}

// Fait avancer la balle d'une image. Renvoie false si elle est perdue.
static bool moveBall(Game& g) {
    Ball& b = g.ball;
    b.x += b.vx;
    b.y += b.vy;

    // Murs de gauche et de droite
    if (b.x < 0) {
        b.x  = 0;
        b.vx = -b.vx;
    } else if (b.x + BALL_SIZE > SCREEN_WIDTH) {
        b.x  = SCREEN_WIDTH - BALL_SIZE;
        b.vx = -b.vx;
    }

    // Mur du haut (sous le bandeau du score)
    if (b.y < SCORE_BAR_HEIGHT) {
        b.y  = SCORE_BAR_HEIGHT;
        b.vy = -b.vy;
    }

    // Raquette, seulement si la balle descend vers elle
    if (b.vy > 0 && ballTouchesPaddle(b, g.paddle)) {
        b.y  = g.paddle.y - BALL_SIZE;
        b.vy = -b.vy;
        g.score++;
    }

    return b.y < SCREEN_HEIGHT;  // false : sortie par le bas
}

static void serveBall(Game& g, uint32_t nowMs) {
    g.ball.x      = (SCREEN_WIDTH - BALL_SIZE) / 2.0f;
    g.ball.y      = SCORE_BAR_HEIGHT + 20;
    g.ball.vx     = random(2) ? 0.6f * BALL_SPEED : -0.6f * BALL_SPEED;
    g.ball.vy     = BALL_SPEED;
    g.serveTimeMs = nowMs + SERVE_DELAY_MS;
}

static void gameUpdate(Game& g, float joystickX, bool startPressed, uint32_t nowMs) {
    switch (g.state) {
        case GameState::Title:
            if (startPressed) {
                g.score    = 0;
                g.lives    = START_LIVES;
                g.paddle.x = (SCREEN_WIDTH - PADDLE_WIDTH) / 2.0f;
                serveBall(g, nowMs);
                g.state    = GameState::Playing;
            }
            break;

        case GameState::Playing:
            movePaddle(g, joystickX);
            if (nowMs >= g.serveTimeMs && !moveBall(g)) {
                g.lives--;
                if (g.lives == 0) {
                    g.state = GameState::GameOver;
                } else {
                    serveBall(g, nowMs);
                }
            }
            break;

        case GameState::GameOver:
            if (startPressed) {
                g.state = GameState::Title;
            }
            break;
    }
}

// --- Affichage (sans scintillement) ---
static bool screenIsValid = false;
static GameState drawnState;
static int drawnPaddleX, drawnBallX, drawnBallY, drawnScore, drawnLives;

static bool rectsOverlap(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2) {
    return x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2;
}

static void drawCenteredText(const char* text, int y, uint8_t textSize, uint16_t color) {
    int width = (int)strlen(text) * 6 * textSize;
    int x     = (SCREEN_WIDTH - width) / 2;
    tft.setTextSize(textSize);
    tft.setTextColor(color);
    tft.setCursor(x, y);
    tft.print(text);
}

static void drawScoreBar(const Game& g) {
    tft.fillRect(0, 0, SCREEN_WIDTH, SCORE_BAR_HEIGHT, ST77XX_BLACK);
    tft.drawFastHLine(0, SCORE_BAR_HEIGHT - 1, SCREEN_WIDTH, ST77XX_WHITE);

    char buf[32];
    snprintf(buf, sizeof(buf), "Score %-3d Vies %d", g.score, g.lives);
    drawCenteredText(buf, 4, 2, ST77XX_WHITE);

    drawnScore = g.score;
    drawnLives = g.lives;
}

static void drawTitleScreen() {
    tft.fillScreen(ST77XX_BLACK);
    drawCenteredText("PONG", 90, 4, ST77XX_WHITE);
    drawCenteredText("Appuyez sur", 180, 2, ST77XX_WHITE);
    drawCenteredText("le joystick", 205, 2, ST77XX_WHITE);
}

static void drawGameOverScreen(const Game& g) {
    tft.fillScreen(ST77XX_BLACK);
    drawCenteredText("GAME OVER", 75, 3, ST77XX_WHITE);

    char buf[24];
    snprintf(buf, sizeof(buf), "Score : %d", g.score);
    drawCenteredText(buf, 130, 2, ST77XX_WHITE);

    drawCenteredText("Appuyez sur", 200, 2, ST77XX_WHITE);
    drawCenteredText("le joystick", 225, 2, ST77XX_WHITE);
}

static void drawPlayingScreen(const Game& g) {
    tft.fillScreen(ST77XX_BLACK);
    drawScoreBar(g);

    drawnPaddleX = (int)g.paddle.x;
    drawnBallX   = (int)g.ball.x;
    drawnBallY   = (int)g.ball.y;

    tft.fillRect(drawnPaddleX, (int)g.paddle.y, PADDLE_WIDTH, PADDLE_HEIGHT, ST77XX_WHITE);
    tft.fillRect(drawnBallX, drawnBallY, BALL_SIZE, BALL_SIZE, ST77XX_WHITE);
}

static void updatePlayingScreen(const Game& g) {
    int paddleY = (int)g.paddle.y;

    // La raquette, si elle a bougé
    int px = (int)g.paddle.x;
    if (px != drawnPaddleX) {
        tft.fillRect(drawnPaddleX, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT, ST77XX_BLACK);
        tft.fillRect(px, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT, ST77XX_WHITE);
        drawnPaddleX = px;
    }

    // La balle, si elle a bougé
    int bx = (int)g.ball.x;
    int by = (int)g.ball.y;
    if (bx != drawnBallX || by != drawnBallY) {
        tft.fillRect(drawnBallX, drawnBallY, BALL_SIZE, BALL_SIZE, ST77XX_BLACK);
        if (rectsOverlap(drawnBallX, drawnBallY, BALL_SIZE, BALL_SIZE,
                         drawnPaddleX, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT)) {
            tft.fillRect(drawnPaddleX, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT, ST77XX_WHITE);
        }
        tft.fillRect(bx, by, BALL_SIZE, BALL_SIZE, ST77XX_WHITE);
        drawnBallX = bx;
        drawnBallY = by;
    }

    // Le bandeau, seulement si le score ou les vies ont changé
    if (g.score != drawnScore || g.lives != drawnLives) {
        drawScoreBar(g);
    }
}

static void rendererDraw(const Game& g) {
    if (!screenIsValid || g.state != drawnState) {
        switch (g.state) {
            case GameState::Title:    drawTitleScreen();      break;
            case GameState::Playing:  drawPlayingScreen(g);   break;
            case GameState::GameOver: drawGameOverScreen(g);  break;
        }
        drawnState    = g.state;
        screenIsValid = true;
        return;
    }

    if (g.state == GameState::Playing) {
        updatePlayingScreen(g);
    }
}

// --- Cycle principal ---
void setup() {
    Serial.begin(115200);

    pinMode(PIN_BUTTON, INPUT_PULLUP);
    pinMode(PIN_JOYSTICK_SELECT, INPUT_PULLUP);
    pinMode(PIN_BUZZER, OUTPUT);
    analogReadResolution(12);
    calibrateJoystick();

    SPI.begin(PIN_TFT_SCK, -1, PIN_TFT_MOSI, PIN_TFT_CS);
    tft.init(240, 320, SPI_MODE3);
    tft.setRotation(2);

    game.paddle.y = SCREEN_HEIGHT - PADDLE_MARGIN - PADDLE_HEIGHT;
    game.state    = GameState::Title;
}

void loop() {
    static uint32_t lastFrameMs = 0;
    uint32_t nowMs = millis();
    if (nowMs - lastFrameMs < FRAME_TIME_MS) {
        return;
    }
    lastFrameMs = nowMs;

    // 1. Lire
    float joystickX   = normalizeJoystick(analogRead(PIN_JOYSTICK_X), joystickCenterX);
    bool startPressed = justPressed(selectButton);

    // 2. Calculer
    gameUpdate(game, joystickX, startPressed, nowMs);

    // 3. Afficher
    rendererDraw(game);
}