#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

// Configurações WiFi
const char* ssid = "SUA_REDE_WIFI";
const char* password = "SUA_SENHA_WIFI";

// Configuração da API do Gemini
const String apiKey = "SUA_API_KEY";
const String endpoint = "https://generativelanguage.googleapis.com/v1beta/models/gemini-flash-latest:generateContent";

// Servidor Web
WebServer server(80);

// Função para criar a página HTML
String createPage(String response = "")
{
  String html = "<!DOCTYPE html><html lang='pt'><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>ESP32 + Gemini</title>";
  html += "<style>"
    "* { box-sizing: border-box; margin: 0; padding: 0; }"
    "body { font-family: 'Segoe UI', sans-serif; background: #0f0f1a; color: #e0e0e0; display: flex; justify-content: center; padding: 30px 16px; min-height: 100vh; }"
    ".container { width: 100%; max-width: 700px; }"
    "h1 { text-align: center; font-size: 1.6rem; margin-bottom: 4px; color: #a78bfa; }"
    ".subtitle { text-align: center; font-size: 0.85rem; color: #6b7280; margin-bottom: 28px; }"
    "form { display: flex; flex-direction: column; gap: 12px; }"
    "textarea { background: #1e1e2e; border: 1px solid #3b3b5c; border-radius: 10px; color: #e0e0e0; font-size: 1rem; padding: 14px; resize: vertical; min-height: 100px; outline: none; transition: border 0.2s; }"
    "textarea:focus { border-color: #a78bfa; }"
    "button { background: #7c3aed; color: white; border: none; border-radius: 10px; padding: 14px; font-size: 1rem; cursor: pointer; transition: background 0.2s; }"
    "button:hover { background: #6d28d9; }"
    "button:active { background: #5b21b6; }"
    ".response-box { margin-top: 28px; background: #1e1e2e; border: 1px solid #3b3b5c; border-radius: 10px; padding: 20px; }"
    ".response-box h2 { font-size: 0.9rem; text-transform: uppercase; letter-spacing: 0.05em; color: #a78bfa; margin-bottom: 12px; }"
    ".response-text { line-height: 1.7; white-space: pre-wrap; font-size: 0.97rem; color: #d1d5db; }"
    ".loading { display: none; text-align: center; color: #6b7280; margin-top: 16px; font-size: 0.9rem; }"
    "</style></head><body>";
  html += "<div class='container'>";
  html += "<h1>ESP32 + Gemini</h1>";
  html += "<p class='subtitle'>Powered by Google Gemini 2.0 Flash</p>";
  html += "<form action='/ask' method='POST' onsubmit=\"document.getElementById('loading').style.display='block';document.querySelector('button').disabled=true;\">";
  html += "<textarea id='question' name='question' placeholder='Digite sua pergunta...' required></textarea>";
  html += "<button type='submit'>Enviar</button>";
  html += "</form>";
  html += "<p class='loading' id='loading'>Aguardando resposta da IA...</p>";

  if (response != "")
  {
    html += "<div class='response-box'><h2>Resposta</h2><div class='response-text'>" + response + "</div></div>";
  }

  html += "</div></body></html>";
  return html;
}

// Função para enviar a pergunta para a API Gemini
String askGemini(String question)
{
  WiFiClientSecure client;
  HTTPClient http;
  client.setInsecure(); // Desabilita verificação SSL (suficiente para uso pessoal)

  http.begin(client, endpoint);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("x-goog-api-key", apiKey);
  http.setTimeout(10000); // Timeout de 10 segundos

  // Monta o JSON da requisição com ArduinoJson para tratar caracteres especiais
  DynamicJsonDocument reqDoc(1024);

  // Habilita Google Search para dados em tempo real
  JsonArray tools = reqDoc.createNestedArray("tools");
  JsonObject tool = tools.createNestedObject();
  tool.createNestedObject("googleSearch");

  JsonArray contents = reqDoc.createNestedArray("contents");
  JsonObject msg = contents.createNestedObject();
  msg["role"] = "user";
  JsonArray parts = msg.createNestedArray("parts");
  JsonObject part = parts.createNestedObject();
  part["text"] = question;
  String jsonRequest;
  serializeJson(reqDoc, jsonRequest);

  Serial.println("Enviando requisição para a API Gemini...");

  int httpResponseCode = http.POST(jsonRequest);
  String payload = http.getString();

  Serial.print("Código de resposta HTTP: ");
  Serial.println(httpResponseCode);

  if (httpResponseCode > 0)
  {
    Serial.print("Resposta da API: ");
    Serial.println(payload);
  }
  else
  {
    Serial.print("Erro na requisição: ");
    Serial.println(http.errorToString(httpResponseCode).c_str());
  }

  http.end();

  if (httpResponseCode == 200)
  {
    DynamicJsonDocument doc(8192);
    DeserializationError error = deserializeJson(doc, payload);
    if (!error)
    {
      const char* response = doc["candidates"][0]["content"]["parts"][0]["text"];
      return response ? String(response) : "Resposta vazia da API.";
    }
    else
    {
      Serial.print("Erro ao analisar JSON: ");
      Serial.println(error.c_str());
      return "Erro ao analisar resposta da API.";
    }
  }
  else
  {
    return "Erro ao se comunicar com a API Gemini (HTTP " + String(httpResponseCode) + ")";
  }
}

// Rota para a página inicial
void handleRoot()
{
  server.send(200, "text/html", createPage());
}

// Rota para processar a pergunta
void handleAsk()
{
  if (server.method() == HTTP_POST)
  {
    if (server.hasArg("question"))
    {
      String question = server.arg("question");
      String response = askGemini(question);
      server.send(200, "text/html", createPage(response));
    }
    else
    {
      server.send(400, "text/plain", "Pergunta não fornecida");
    }
  }
  else
  {
    server.send(405, "text/plain", "Método não permitido. Utilize POST.");
  }
}

void setup()
{
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.println("Conectando ao WiFi...");
  }
  Serial.println("Conectado!");

  Serial.print("Endereço IP do ESP32: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/ask", HTTP_ANY, handleAsk);

  server.begin();
  Serial.println("Servidor iniciado");
}

void loop()
{
  // Reconexão automática ao WiFi se cair
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("WiFi desconectado. Reconectando...");
    WiFi.reconnect();
    delay(5000);
  }

  server.handleClient();
}
