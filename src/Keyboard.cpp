#include "Keyboard.h"

static const uint8_t desc_hid_report[] = {
  TUD_HID_REPORT_DESC_KEYBOARD(HID_REPORT_ID(HID_REPORT_ID_KEYBOARD))
};

Keyboard_ Keyboard;

// Construtor: registra o teclado antes do USB iniciar
Keyboard_::Keyboard_() : hid() {
  active = false;
  clear();
  hid.addDevice(this, sizeof(desc_hid_report));
}

uint16_t Keyboard_::_onGetDescriptor(uint8_t* buffer) {
  memcpy(buffer, desc_hid_report, sizeof(desc_hid_report));
  return sizeof(desc_hid_report);
}

// Inicializa o teclado
void Keyboard_::begin() {
  if (active) return;
  hid.begin();
  USB.begin();
  // Espera ate 2 s o host reconhecer o dispositivo
  uint32_t inicio = millis();
  while (!hid.ready() && millis() - inicio < 2000) delay(10);
  active = true;
}

// Encerra o teclado
void Keyboard_::end() {
  clear();
  sendReport();  // solta tudo antes de desativar
  active = false;
}

// Limpa todos os estados (nao envia)
void Keyboard_::clear() {
  report.modifier = 0;
  report.reserved = 0;
  for (int i = 0; i < 6; i++) report.keys[i] = 0;
}

// Pressiona uma tecla (mantém pressionada)
void Keyboard_::press(uint8_t key) {
  if (!active) return;
  
  if (isModifierKey(key)) {
    // Set bit do modificador
    report.modifier |= 1 << (key - KEY_CTRL);
  } else {
    // Adiciona à lista de teclas
    bool found = false;
    for (int i = 0; i < 6; i++) {
      if (report.keys[i] == key) {
        found = true;
        break;
      }
    }
    if (!found) {
      for (int i = 0; i < 6; i++) {
        if (report.keys[i] == 0) {
          report.keys[i] = key;
          break;
        }
      }
    }
  }
  sendReport();
}

// Libera uma tecla
void Keyboard_::release(uint8_t key) {
  if (!active) return;
  
  if (isModifierKey(key)) {
    // Clear bit do modificador
    report.modifier &= ~(1 << (key - KEY_CTRL));
  } else {
    // Remove da lista de teclas
    for (int i = 0; i < 6; i++) {
      if (report.keys[i] == key) {
        report.keys[i] = 0;
        break;
      }
    }
  }
  sendReport();
}

// Pressiona e libera uma tecla
void Keyboard_::write(uint8_t key) {
  press(key);
  delay(10);
  release(key);
}

// Imprime uma string
int Keyboard_::print(const char* str) {
  int count = 0;
  while (*str) {
    count += print(*str++);
  }
  return count;
}

// Imprime um caractere
int Keyboard_::print(char c) {
  uint8_t code = asciiToHid(c);
  if (code == 0) return 0;

  bool addShift = needsShift(c) && !isPressed(KEY_SHIFT);
  if (addShift) {
    press(KEY_SHIFT);
    delay(10);
  }
  write(code);
  if (addShift) {
    release(KEY_SHIFT);
    delay(10);
  }
  return 1;
}

// Caracteres que exigem Shift (layout US)
bool Keyboard_::needsShift(char c) {
  if (c >= 'A' && c <= 'Z') return true;
  return c != '\0' && strchr("!@#$%^&*()_+{}|:\"~<>?", c) != nullptr;
}

// Imprime um número
void Keyboard_::print(int number) {
  char buffer[16];
  snprintf(buffer, sizeof(buffer), "%d", number);
  print(buffer);
}

// Verifica se uma tecla está pressionada
bool Keyboard_::isPressed(uint8_t key) {
  if (isModifierKey(key)) {
    return (report.modifier & (1 << (key - KEY_CTRL))) != 0;
  }
  for (int i = 0; i < 6; i++) {
    if (report.keys[i] == key) {
      return true;
    }
  }
  return false;
}

// Verifica se é um modificador
bool Keyboard_::isModifier(uint8_t key) {
  return isModifierKey(key);
}

// Obtém o report atual (para debug)
KeyboardReport Keyboard_::getReport() {
  return report;
}

// Envia o report atual via USB
void Keyboard_::sendReport() {
  if (!active) return;
  hid.SendReport(HID_REPORT_ID_KEYBOARD, &report, sizeof(report));
}

// Converte caractere ASCII para código HID
uint8_t Keyboard_::asciiToHid(char c) {
  // Tabela de conversão ASCII para HID
  switch (c) {
    // Letras minúsculas e maiúsculas
    case 'a': case 'A': return KEY_A;
    case 'b': case 'B': return KEY_B;
    case 'c': case 'C': return KEY_C;
    case 'd': case 'D': return KEY_D;
    case 'e': case 'E': return KEY_E;
    case 'f': case 'F': return KEY_F;
    case 'g': case 'G': return KEY_G;
    case 'h': case 'H': return KEY_H;
    case 'i': case 'I': return KEY_I;
    case 'j': case 'J': return KEY_J;
    case 'k': case 'K': return KEY_K;
    case 'l': case 'L': return KEY_L;
    case 'm': case 'M': return KEY_M;
    case 'n': case 'N': return KEY_N;
    case 'o': case 'O': return KEY_O;
    case 'p': case 'P': return KEY_P;
    case 'q': case 'Q': return KEY_Q;
    case 'r': case 'R': return KEY_R;
    case 's': case 'S': return KEY_S;
    case 't': case 'T': return KEY_T;
    case 'u': case 'U': return KEY_U;
    case 'v': case 'V': return KEY_V;
    case 'w': case 'W': return KEY_W;
    case 'x': case 'X': return KEY_X;
    case 'y': case 'Y': return KEY_Y;
    case 'z': case 'Z': return KEY_Z;
    
    // Números
    case '1': case '!': return KEY_1;
    case '2': case '@': return KEY_2;
    case '3': case '#': return KEY_3;
    case '4': case '$': return KEY_4;
    case '5': case '%': return KEY_5;
    case '6': case '^': return KEY_6;
    case '7': case '&': return KEY_7;
    case '8': case '*': return KEY_8;
    case '9': case '(': return KEY_9;
    case '0': case ')': return KEY_0;
    
    // Caracteres especiais
    case '\r': case '\n': return KEY_RETURN;
    case '\t': return KEY_TAB;
    case ' ': return KEY_SPACE;
    case '-': case '_': return KEY_MINUS;
    case '=': case '+': return KEY_EQUAL;
    case '[': case '{': return KEY_LEFTBRACE;
    case ']': case '}': return KEY_RIGHTBRACE;
    case '\\': case '|': return KEY_BACKSLASH;
    case ';': case ':': return KEY_SEMICOLON;
    case '\'': case '"': return KEY_QUOTE;
    case '`': case '~': return KEY_TILDE;
    case ',': case '<': return KEY_COMMA;
    case '.': case '>': return KEY_PERIOD;
    case '/': case '?': return KEY_SLASH;
    case '\b': return KEY_BACKSPACE;
    default: return 0;
  }
}

// Modificadores: 0xE0 a 0xE7
bool Keyboard_::isModifierKey(uint8_t key) {
  return key >= KEY_CTRL && key <= KEY_RGUI;
}