# ESP32S3_Keyboard

Biblioteca de teclado USB HID para ESP32-S3, usando o `USBHID` (TinyUSB) do core ESP32 para Arduino.

## Instalação

1. Baixe o ZIP em **Code > Download ZIP**.
2. Na Arduino IDE: **Sketch > Incluir Biblioteca > Adicionar biblioteca .ZIP**.
3. Em **Tools > USB Mode**, selecione **USB-OTG (TinyUSB)**.

## Uso

```cpp
#include <Keyboard.h>

void setup() {
  Keyboard.begin();
  Keyboard.print("Ola!");
  Keyboard.write(KEY_RETURN);
}

void loop() {}
```

## Funções

| Função | O que faz |
|---|---|
| `begin()` / `end()` | Inicia / encerra o teclado |
| `press(tecla)` | Segura uma tecla |
| `release(tecla)` | Solta uma tecla |
| `write(tecla)` | Pressiona e solta (código `KEY_*`, não ASCII) |
| `print(texto)` | Digita texto, caractere ou número inteiro |
| `isPressed(tecla)` | Diz se a tecla está pressionada |
| `clear()` | Zera o estado local (não envia) |

## Limitações

- Mapeamento de caracteres em layout **US**; em ABNT2 alguns símbolos saem trocados.
- Sem suporte a acentos.
- Até 6 teclas simultâneas, além dos modificadores.
- O nome `Keyboard.h` é o mesmo da biblioteca Keyboard oficial do Arduino; se as duas estiverem instaladas, pode haver conflito.

## Licença

CC0 1.0 Universal
