# ESP32 + Google Gemini

Assistente de IA rodando em um ESP32 WROOM-32D. O microcontrolador sobe um servidor web via WiFi e repassa as perguntas do usuário para a API do Google Gemini, retornando as respostas em uma interface web acessível pelo celular ou computador na mesma rede.

## O que ele faz

- Sobe um servidor web no ESP32 acessível pelo IP local
- Interface web com campo de texto para digitar perguntas
- Envia a pergunta para o Google Gemini com Google Search ativado
- Retorna a resposta com informações em tempo real (notícias, resultados de jogos, cotações, etc.)

## Hardware necessário

| Componente | Valor aproximado |
|---|---|
| ESP32 WROOM-32D | R$ 25–35 |
| Cabo USB | — |

Só isso. Sem display, sem sensores, sem componentes extras.

## Bibliotecas necessárias (Arduino IDE)

Instale via **Sketch > Include Library > Manage Libraries**:

- `ArduinoJson` — Benoit Blanchon
- `WiFi`, `WebServer`, `HTTPClient`, `WiFiClientSecure` — inclusas no pacote ESP32

## Configuração do ambiente

1. Instale o [Arduino IDE](https://www.arduino.cc/en/software)
2. Adicione o suporte ao ESP32 em **File > Preferences > Additional Board URLs**:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. Em **Tools > Board > Boards Manager**, instale `esp32 by Espressif Systems`
4. Selecione a placa: **Tools > Board > ESP32 Arduino > ESP32 Dev Module**

## Como usar

1. Abra `espIA_sketch/espIA_sketch.ino` no Arduino IDE
2. Edite as credenciais WiFi e a API key:
   ```cpp
   const char* ssid     = "SUA_REDE";
   const char* password = "SUA_SENHA";
   const String apiKey  = "SUA_API_KEY";
   ```
3. Gere uma API key gratuita em [aistudio.google.com](https://aistudio.google.com)
4. Faça o upload para o ESP32
5. Abra o Serial Monitor (115200 baud) e anote o IP exibido
6. Acesse o IP pelo navegador na mesma rede WiFi

## Como funciona

```
Celular/PC  →  ESP32 (servidor web)  →  API Gemini (Google)  →  resposta
```

O ESP32 age como um proxy: recebe a pergunta via HTTP POST, monta o JSON da requisição com `googleSearch` ativado, envia para a API Gemini via HTTPS e devolve a resposta em HTML para o navegador.

O Google Search Grounding permite que o modelo busque informações atuais no Google antes de responder, sem limitação de data de corte de conhecimento.

## Modelo utilizado

`gemini-flash-latest` — aponta automaticamente para o modelo Flash mais recente disponível. Na data de publicação deste projeto, resolve para `gemini-3-flash-preview`.

## Onde aplicar este projeto

| Cenário | Descrição |
|---|---|
| **Assistente doméstico** | Fixe o ESP32 na parede ou na geladeira — qualquer celular na rede faz perguntas sem instalar nada |
| **Ponto de informação** | Recepções, oficinas, lojas — cliente escaneia o QR code do IP e tira dúvidas sobre produtos ou serviços |
| **Automação com contexto** | Base para projetos que combinam sensores (temperatura, umidade) com respostas inteligentes da IA |
| **Ensino e prototipagem** | Demonstrar integração de hardware com LLMs em aulas de IoT, embarcados ou IA |
| **Quiosque offline-like** | Ambientes sem acesso fácil a smartphones — o ESP32 serve a interface localmente |
| **Monitoramento com perguntas** | Acoplado a sensores, o usuário pergunta "como está a temperatura hoje?" e recebe análise contextualizada |

## Estrutura do projeto

```
espIA/
├── espIA_sketch/
│   └── espIA_sketch.ino   # Código principal
└── README.md
```
