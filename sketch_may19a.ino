#include<LiquidCrystal.h>
#include <Keypad.h>
LiquidCrystal lcd(2, 3, 4, 5, 6, 7); //rs,e,d4,d5,d6,d7

const byte ROWS = 4; //four rows
const byte COLS = 3; //four columns
//define the cymbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'V', '0', 'C'}
};
byte rowPins[ROWS] = {8, 9, 10, 11}; //connect to the row pinouts of the keypad
byte colPins[COLS] = {A0, A1, A2}; //connect to the column pinouts of the keypad

//initialize an instance of class NewKeypad
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

String password = "1245";
String userinput = "";
void setup()
{
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Pass based");
  lcd.setCursor(0, 1);
  lcd.print("Locking Sys...");
  delay(1000);
  lcd.clear();
}

void loop()
{
  lcd.setCursor(0, 0);
  lcd.print("Enter pass");
  lcd.setCursor(0, 1);
  char key  = customKeypad.getKey();
  if (key)
  {
   
    lcd.print(key);
    delay(250);
    if (key == 'C')
    {
      userinput = "";
      lcd.clear();
      lcd.print("Pass cleared");
      delay(1000);
    }
    else if (key == 'V')
    {
      if (userinput == password)
      {
        lcd.clear();
        lcd.print("Pass matched");
        delay(2000);
        userinput = "";
        lcd.clear();
      }
      else
      {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Pass not matched");
        lcd.setCursor(0, 1);
        lcd.print("Try again....");
        delay(2000);
        userinput = "";
        lcd.clear();
      }
    }
    else
    {
      userinput += key;
    }
  }
}
