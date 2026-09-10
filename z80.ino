// Arduino Mega + Z80 + DS2016

#define IORQ 11
#define MREQ 12
#define CLK 13
#define RD 14
#define WR 15
#define BUSACK 16
#define WAIT 17
#define RESET 19
#define M1 20
#define BUSREQ 21

#define CE 23
#define OE 25
#define WE 27

#define BUTT 18

const int D[8] = { 2, 3, 4, 5, 6, 7, 8, 9 };
const int A[11] = { 49, 47, 45, 43, 41, 39, 37, 35, 33, 31, 29 };

// const uint8_t program[] = {
//   // bytes array
//   0x3E, 0x05,        // ld a,5
//   0x06, 0x03,        // ld b,3
//   0x80,              // add a,b
//   0x32, 0x00, 0x04,  // ld (0400),a
//   0xD3, 0x67,        // out (67),a
//   0x76               // halt
// };

// const uint8_t program[] = {
//   // bytes array
//   0x3E, 0x05,        // ld a,5
//   0x06, 0x03,        // ld b,3
//   0xFE, 0x05,   // CP 0x00
//   0x28, 0x02,         // jr 3
//   0x06, 0x01,        // ld b,1
//   0x80,              // add a,b
//   0x32, 0x00, 0x04,  // ld (0400),a
//   0xD3, 0x67,        // out (67),a
//   0x18, 0xF8         // jr -4
// };

const uint8_t program[] = {
  0x06, 0x00,        // ld b,3
  0xDB, 0x67,   // IN A,(0x67)
  // 0xD3, 0x67,   // out a, 67
  0xFE, 0x00,   // CP 0x00
  0x28, 0x04,   // JR Z, skip
  0x04,         // INC B
  0x78,         // LD A,B
  0xD3, 0x67,   // OUT (0x67),A
  0x18, 0xF4    // JR loop (back to IN)
};

bool pressed = false;
// void button_press() {
//   pressed = true;
// }

void setup() {
  pinMode(CE, OUTPUT);
  digitalWrite(CE, HIGH);
  pinMode(OE, OUTPUT);
  digitalWrite(OE, HIGH);
  pinMode(WE, OUTPUT);
  digitalWrite(WE, HIGH);

  pinMode(IORQ, INPUT);
  pinMode(MREQ, INPUT);
  pinMode(CLK, OUTPUT);
  pinMode(RD, INPUT);
  pinMode(WR, INPUT);
  pinMode(BUSACK, INPUT);
  pinMode(WAIT, OUTPUT);
  digitalWrite(WAIT, HIGH);
  pinMode(BUSREQ, OUTPUT);
  digitalWrite(BUSREQ, HIGH);
  pinMode(RESET, OUTPUT);
  pinMode(M1, INPUT);

  Serial.begin(9600);

  pinMode(BUTT, INPUT);
  // attachInterrupt(digitalPinToInterrupt(BUTT), button_press, RISING);

  Serial.println("begin load");
  digitalWrite(CLK, HIGH);
  load_program();
  delay(1000);
  Serial.println("end load");

  // read_ram(0, sizeof(program));
  digitalWrite(RESET, HIGH);
  pressed = false;
}

bool CLK_HIGH = false;
void loop() {
  if (!CLK_HIGH) {
    digitalWrite(CLK, LOW);
    // Serial.println("low");
  } else {
    digitalWrite(CLK, HIGH);
    // Serial.println("high");
  }
  CLK_HIGH = !CLK_HIGH;
  delay_custom();

  // debug information
  // Serial.print(digitalRead(IORQ));
  // Serial.print(" | ");
  // Serial.print(digitalRead(MREQ));
  // Serial.print(" | ");
  // Serial.print(digitalRead(RD));
  // Serial.print(" | ");
  // Serial.print(digitalRead(WR));
  // Serial.print(" | ");
  // Serial.println(digitalRead(M1));
      // if(pressed) Serial.println("pressed");
  // Serial.println("change ce oe we");
  if (!digitalRead(MREQ)) {
    digitalWrite(CE, LOW);
  }
  if (!digitalRead(RD)) {
    digitalWrite(OE, LOW);
  }
  if (!digitalRead(WR)) {
    digitalWrite(WE, LOW);
  }
  if (!digitalRead(IORQ)) {  // io request
    if (!digitalRead(WR)) {
      Serial.println(read_data_bus());
    } else if (!digitalRead(RD)) {
      pressed = digitalRead(BUTT);
      set_data_bus_output();
      write_data_bus(pressed ? 1 : 0);
    }
  }
  // Serial.println(read_data_bus());
  // Serial.println(read_address_bus());
  // delay_custom();
  if (digitalRead(IORQ)) {  // io request
    set_data_bus_input();
    // pressed = false;
  }
  if (digitalRead(RD)) {
    digitalWrite(OE, HIGH);
  }
  if (digitalRead(WR)) {
    digitalWrite(WE, HIGH);
  }
  if (digitalRead(MREQ)) {
    digitalWrite(CE, HIGH);
  }

  delay_custom();
}

void delay_custom() {
  delay(1);
}

// DEBUG: reading ram
void read_ram(int start, int end) {
  //take_bus();
  set_address_bus_output();
  set_data_bus_input();

  for (int i = start; i < end; i++) {
    write_address_bus(i);
    delay_custom();
    // chip enable low
    digitalWrite(CE, LOW);
    // output enable low
    digitalWrite(OE, LOW);
    delay_custom();

    Serial.println(read_data_bus());
    delay_custom();

    // chip enable high
    digitalWrite(OE, HIGH);
    // output enable high
    digitalWrite(CE, HIGH);
    delay_custom();
  }
  set_address_bus_input();
  set_data_bus_input();

  //release_bus();
}

// LOAD PROGRAM
void load_program() {
  digitalWrite(RESET, LOW);
  // "RESET must be active for a minimum of three full clock cycles
  // before a reset operation is complete."
  for (int i = 0; i < 4; i++) {
    digitalWrite(CLK, LOW);
    delay_custom();
    digitalWrite(CLK, HIGH);
    delay_custom();
  }

  set_address_bus_output();
  set_data_bus_output();
  for (int i = 0; i < sizeof(program); i++) {
    // write addresses
    write_address_bus(i);
    // write data
    write_data_bus(program[i]);
    delay_custom();

    // chip enable low
    digitalWrite(CE, LOW);
    // write enable low
    digitalWrite(WE, LOW);
    delay_custom();  // >190 ns

    // chip enable high
    digitalWrite(WE, HIGH);
    // write enable high
    digitalWrite(CE, HIGH);
    delay_custom();
  }

  set_data_bus_input();
  set_address_bus_input();
  //digitalWrite(RESET, HIGH);
}


// BUS FUNCTIONS

void take_bus() {
  digitalWrite(BUSREQ, LOW);
  while (digitalRead(BUSACK) == HIGH)
    ;
}

void release_bus() {
  digitalWrite(BUSREQ, HIGH);
  while (digitalRead(BUSACK) == LOW)
    ;
}

// DATA BUS FUNCTIONS

void set_data_bus_input() {
  for (int i = 0; i < 8; i++)
    pinMode(D[i], INPUT);
}

void set_data_bus_output() {
  for (int i = 0; i < 8; i++)
    pinMode(D[i], OUTPUT);
}

int read_data_bus() {
  int value = 0;
  for (int i = 0; i < 8; i++) {
    value |= digitalRead(D[i]) << i;
  }
  return value;
}

void write_data_bus(int value) {
  for (int i = 0; i < 8; i++) {
    digitalWrite(D[i], (value >> i) & 1);
  }
}

// ADDRESS BUS FUNCTIONS

void set_address_bus_input() {
  for (int i = 0; i < 11; i++)
    pinMode(A[i], INPUT);
}

void set_address_bus_output() {
  for (int i = 0; i < 11; i++)
    pinMode(A[i], OUTPUT);
}

int read_address_bus() {
  int value = 0;
  for (int i = 0; i < 11; i++) {
    value |= digitalRead(A[i]) << i;
  }

  return value;
}

void write_address_bus(int value) {
  for (int i = 0; i < 11; i++) {
    digitalWrite(A[i], (value >> i) & 1);
  }
}