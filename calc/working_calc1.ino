#include <LiquidCrystal.h>
#include <Keypad.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const byte ROWS = 4;
const byte COLS = 4;
char keys [ROWS][COLS] = {
  {'1', '2', '3', '+'},
  {'4', '5', '6', '-'},
  {'7', '8', '9', '/'},
  {'.', '0', '=', '*'}
};

byte rowPins[ROWS] = {10, 9, 8, 7};
byte colPins[COLS] = {6, 13, A0, A1};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const int btnClear = A2;
const int btnDel = A3;

String num1 = "";
String num2 = "";
char operation = 0;
bool enteringSecondNum = false;
bool calculationDone = false;

void setup() {
  pinMode(btnClear, INPUT_PULLUP);
  pinMode(btnDel, INPUT_PULLUP);
  
  lcd.begin(16, 2);
  lcd.print("Calculator Ready");
  delay(1000);
  lcd.clear();
}

void loop() {
  if (digitalRead(btnClear) == LOW) {
    resetCalculator();
    delay(250);
    return;
  }
  if (digitalRead(btnDel) == LOW) {
    handleDelete();
    delay(250);
    return;
  }
  
  char key = keypad.getKey();
  if (key == NO_KEY) return;
  
  if ((key >= '0' && key <= '9') || key == '.') {
    if (calculationDone){
      resetCalculator();
    }
    
    if (!enteringSecondNum) {
      if (key == '.' && num1.indexOf('.') != -1) return;
      if (key == '.' && num1 == "") num1 = "0";
      num1 += key;
    } else {
      if (key == '.' && num2.indexOf('.') != -1) return;
      if (key == '.' && num2 == "") num2 = "0";
      num2 += key;
    }
    updateDisplayLine1();
  }
  
  else if (key == '+' || key == '-' || key == '/' || key == '*') {
    if (num1 == "") return;
    
    if (calculationDone) {
      calculationDone = false;
      operation = key;
      enteringSecondNum = true;
      lcd.setCursor(0,1);
      lcd.print("                ");
      updateDisplayLine1();
      return;
    }
    
    if (enteringSecondNum && num2 != "") {
      if (!evaluateStep()) return;
    }
    
    operation = key;
    enteringSecondNum = true;
    updateDisplayLine1();
  }
  
  else if (key == '=') {
    if (enteringSecondNum && num2 != "" && !calculationDone) {
      if (evaluateStep()) {
        lcd.setCursor(0,1);
        lcd.print("= ");
        lcd.print(num1);
        calculationDone = true;
      }
    }
  }
}

bool evaluateStep() {
  double val1 = num1.toDouble();
  double val2 = num2.toDouble();
  
  if (operation == '/' && val2 == 0) {
    lcd.setCursor(0,1);
    lcd.print("Math Error      ");
    calculationDone = true;
    return false;
  }
  
  double result = 0;
  if (operation == '+') result = val1 + val2;
  if (operation == '-') result = val1 - val2;
  if (operation == '*') result = val1 * val2;
  if (operation == '/') result = val1 / val2;
  
  num1 = formatNumber(result);
  num2 = "";
  operation = 0;
  enteringSecondNum = false;
  return true;
}

String formatNumber (double val) {
  String str = String(val, 4);
  while (str.endsWith("0")) {
    str.remove(str.length() - 1);
  }
  if (str.endsWith(".")) {
    str.remove(str.length()-1);
  }
  
  return str;
}

void handleDelete() {
  if (calculationDone) {
    resetCalculator();
    return;
  }
  
  if (enteringSecondNum) {
    if (num2.length() > 0) {
      num2.remove(num2.length() - 1);
    } else {
      operation = 0;
      enteringSecondNum = false;
    }
  } else if (num1.length() > 0) {
    num1.remove(num1.length() - 1);
  }
  
  updateDisplayLine1();
}

void updateDisplayLine1() {
  lcd.setCursor(0,0);
  lcd.print("                ");
  lcd.setCursor(0, 0);
  
  String displayStr = num1;
  if (operation != 0) {
    displayStr += " ";
    displayStr += operation;
    displayStr += " ";
    displayStr += num2;
  }
  
  if (displayStr.length() > 16) {
    displayStr = displayStr.substring(displayStr.length() - 16);
  }
  lcd.print(displayStr);
}

void calculateResult() {
  double val1 = num1.toDouble();
  double val2 = num2.toDouble();
  
  lcd.setCursor(0, 1);
  if (operation == '/' && val2 == 0) {
    lcd.print("Math Error");
  } else{
    double result = 0;
    if (operation == '+') result = val1 + val2;
    if (operation == '-') result = val1 - val2;
    if (operation == '*') result = val1 * val2;
    if (operation == '/') result = val1 / val2;
    
    lcd.print("= ");
    lcd.print(result, 4);
  }
  calculationDone = true;
}

void resetCalculator() {
  num1 = "";
  num2 = "";
  operation = 0;
  enteringSecondNum = false;
  calculationDone = false;
  lcd.clear();
}
