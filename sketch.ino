#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST   4
#define TFT_MOSI 13
#define TFT_CLK  14

#define BTN_PLAY 26
#define BTN_NEXT 27

SPIClass hspi(HSPI);
Adafruit_ILI9341 tft = Adafruit_ILI9341(&hspi, TFT_DC, TFT_CS, TFT_RST);

#define BG_COLOR      0x0841  
#define SPOTIFY_GREEN 0x1DB4  
#define CYAN_BTN      0x06DF 
#define BAR_GRAY      0x4208  

struct Song {
  String title;
  String artist;
  int duration;       
  uint16_t coverColor;
};

Song playlist[] = {
  {"Without Me", "Eminem", 290, 0x296A},
  {"Pure", "Sienna Spiro", 215, 0x4188},
  {"Afterlife", "Avenged Sevenfold", 351, 0x5082}
};

int totalSongs = 3;
int currentIdx = 0;
int elapsed = 0;
bool isPlaying = true;
unsigned long lastSecond = 0;

void drawFullUI();
void drawPlayButton();
void drawProgress();

void setup() {
  Serial.begin(115200);
  Serial.println("Booting Spotify Mini Player...");

  pinMode(BTN_PLAY, INPUT_PULLUP);
  pinMode(BTN_NEXT, INPUT_PULLUP);

  hspi.begin(TFT_CLK, -1, TFT_MOSI, TFT_CS);

  tft.begin();
  tft.setRotation(1);          
  tft.fillScreen(BG_COLOR);

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(40, 100);
  tft.print("Spotify Mini");
  delay(800);

  drawFullUI();
  Serial.println("Ready!");
}

void loop() {
  if (digitalRead(BTN_PLAY) == LOW) {
    isPlaying = !isPlaying;
    drawPlayButton();
    Serial.println(isPlaying ? "PLAY" : "PAUSE");
    delay(250);
  }

  if (digitalRead(BTN_NEXT) == LOW) {
    currentIdx = (currentIdx + 1) % totalSongs;
    elapsed = 0;
    isPlaying = true;
    lastSecond = millis();
    drawFullUI();
    Serial.print("Next -> ");
    Serial.println(playlist[currentIdx].title);
    delay(250);
  }

  if (isPlaying && millis() - lastSecond >= 1000) {
    lastSecond = millis();
    elapsed++;
    if (elapsed > playlist[currentIdx].duration) {
      currentIdx = (currentIdx + 1) % totalSongs;
      elapsed = 0;
      drawFullUI();
    } else {
      drawProgress();
    }
  }
}

void drawFullUI() {
  tft.fillScreen(BG_COLOR);

  tft.fillRoundRect(16, 20, 110, 110, 6, playlist[currentIdx].coverColor);
  tft.drawRoundRect(16, 20, 110, 110, 6, ILI9341_WHITE);
  tft.fillTriangle(71, 45, 50, 115, 92, 115, 0x10A2);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(1);
  tft.setCursor(32, 32);
  tft.print("ALBUM ART");

  tft.fillCircle(148, 28, 4, SPOTIFY_GREEN);
  tft.setTextColor(SPOTIFY_GREEN);
  tft.setTextSize(1);
  tft.setCursor(157, 25);
  tft.print("SPOTIFY");

  for (int i = 0; i < 4; i++) {
    tft.fillRect(280 + (i * 5), 24, 3, 8, SPOTIFY_GREEN);
  }

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(144, 52);
  tft.print(playlist[currentIdx].title);
  tft.drawFastHLine(144, 72, 155, BAR_GRAY);

  tft.setTextColor(0xCE79);
  tft.setTextSize(1);
  tft.setCursor(144, 85);
  tft.print(playlist[currentIdx].artist);

  drawPlayButton();
  drawProgress();
}

void drawPlayButton() {
  tft.fillRect(16, 140, 110, 80, BG_COLOR);
  tft.fillCircle(71, 168, 22, CYAN_BTN);

  if (isPlaying) {
    tft.fillRect(65, 159, 4, 18, BG_COLOR);
    tft.fillRect(74, 159, 4, 18, BG_COLOR);
    tft.setTextColor(CYAN_BTN);
    tft.setTextSize(1);
    tft.setCursor(50, 198);
    tft.print("PLAYING");
  } else {
    tft.fillTriangle(66, 158, 66, 178, 81, 168, BG_COLOR);
    tft.setTextColor(0x8410);
    tft.setTextSize(1);
    tft.setCursor(53, 198);
    tft.print("PAUSED");
  }
}

void drawProgress() {
  int total = playlist[currentIdx].duration;
  tft.fillRect(142, 155, 165, 45, BG_COLOR);

  tft.fillRoundRect(144, 162, 156, 4, 2, BAR_GRAY);

  int progWidth = map(elapsed, 0, total, 0, 156);
  if (progWidth < 0) progWidth = 0;
  if (progWidth > 156) progWidth = 156;

  tft.fillRoundRect(144, 162, progWidth, 4, 2, ILI9341_WHITE);
  tft.fillCircle(144 + progWidth, 164, 4, ILI9341_WHITE);

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(1);
  tft.setCursor(144, 178);
  tft.printf("%d:%02d", elapsed / 60, elapsed % 60);

  tft.setCursor(272, 178);
  tft.printf("%d:%02d", total / 60, total % 60);
}