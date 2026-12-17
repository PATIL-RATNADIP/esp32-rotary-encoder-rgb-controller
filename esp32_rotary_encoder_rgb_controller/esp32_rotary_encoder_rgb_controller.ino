#include <Wire.h>
#include <Adafruit_NeoPixel.h>

#include <LiquidCrystal_I2C.h>


// ---------------- PIN CONFIGURATION ----------------


#define LED_PIN	5
#define NUM_LEDS	30


#define CLK_PIN	18
#define DT_PIN	19
#define BUTTON_PIN	25
#define LCD_SDA	21
#define LCD_SCL	22
//	OBJECTS


// Change 0x27 to 0x3F if required LiquidCrystal_I2C lcd(0x27, 16, 2);

Adafruit_NeoPixel strip( NUM_LEDS, LED_PIN,
NEO_GRB + NEO_KHZ800
);

//	COLOUR SETTINGS


struct RGB { uint8_t r; uint8_t g; uint8_t b;
const char* name;
};


RGB colors[] = {
{255, 0, 0, "RED"},
{0, 255, 0, "GREEN"},
{0, 0, 255, "BLUE"},
{255, 255, 0, "YELLOW"},
{180, 0, 255, "PURPLE"},
{255, 255, 255, "WHITE"}
};


const int totalColors = 6;


//	VARIABLES


int colorIndex = 0;

int brightness = 50; // Initial brightness in %


int lastCLK;


int lastButtonState = HIGH;


unsigned long lastButtonTime = 0;


const unsigned long debounceDelay = 200;


//	UPDATE LED STRIP


void updateLEDs() {


RGB selected = colors[colorIndex];


// Convert percentage into 0-255 brightness int level = map(brightness, 0, 100, 0, 255);

// Scale each RGB channel
uint8_t red = (selected.r * level) / 255; uint8_t green = (selected.g * level) / 255; uint8_t blue = (selected.b * level) / 255;

// Apply colour to every LED

for (int i = 0; i < NUM_LEDS; i++) {


strip.setPixelColor( i,
strip.Color(red, green, blue)
);
}


strip.show();
}


//	UPDATE LCD


void updateLCD() {


lcd.setCursor(0, 0); lcd.print("Color: "); lcd.print(colors[colorIndex].name); lcd.print("	");

lcd.setCursor(0, 1); lcd.print("PWM: "); lcd.print(brightness); lcd.print("%	");
}

//	ROTARY ENCODER


void readEncoder() {


int currentCLK = digitalRead(CLK_PIN);


// Detect falling edge of CLK
if (currentCLK != lastCLK && currentCLK == LOW) {


if (digitalRead(DT_PIN) != currentCLK) {


// Clockwise rotation brightness += 5;

} else {


// Anticlockwise rotation brightness -= 5;
}


// Limit brightness from 0 to 100 brightness = constrain(brightness, 0, 100);

updateLEDs();

updateLCD();


Serial.print("Brightness: "); Serial.print(brightness); Serial.println("%");
}


lastCLK = currentCLK;
}


//	PUSH BUTTON


void readButton() {


int buttonState = digitalRead(BUTTON_PIN);


if (buttonState == LOW && lastButtonState == HIGH &&
millis() - lastButtonTime > debounceDelay) {


lastButtonTime = millis();


// Change to next colour colorIndex++;

if (colorIndex >= totalColors) { colorIndex = 0;
}


updateLEDs(); updateLCD();

Serial.print("Selected Colour: "); Serial.println(colors[colorIndex].name);
}


lastButtonState = buttonState;
}


//	SETUP


void setup() {


Serial.begin(115200);


// Initialize I2C LCD Wire.begin(LCD_SDA, LCD_SCL);

lcd.init(); lcd.backlight();

// Initialize encoder
pinMode(CLK_PIN, INPUT_PULLUP); pinMode(DT_PIN, INPUT_PULLUP);

// Initialize push button pinMode(BUTTON_PIN, INPUT_PULLUP);

lastCLK = digitalRead(CLK_PIN);


// Initialize LED strip strip.begin(); strip.show();

// Initial display lcd.setCursor(0, 0); lcd.print("ESP32 LED CTRL");

lcd.setCursor(0, 1); lcd.print("Starting...");

delay(1500);


// Initial LED and LCD output updateLEDs();

updateLCD();
}


//	MAIN LOOP


void loop() {


readEncoder();


readButton();
}