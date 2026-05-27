#include <Arduino.h>

const uint8_t fanPin = 6; // Пін керування реле/вентилятором

// --- НАЛАШТУВАННЯ ЧАСУ (ДЛЯ НАЛАГОДЖЕННЯ) ---
// Зараз налаштовано: період 12 секунд, робота 3 секунди (пропорція 15 хв / 1 год)
const uint32_t TIME_WORK_SEC = 3;  // працює (для тесту: 3 сек)
const uint32_t TIME_IDLE_SEC = 9;  // відпочиває (для тесту: 9 сек)

hw_timer_t *fanTimer = NULL;
volatile bool fanState = false;

// --- ФУНКЦІЯ ПЕРЕРИВАННЯ ТАЙМЕРА ---
void IRAM_ATTR onTimer() {
  if (!fanState) {
    // Якщо вентилятор був вимкнений -> вмикаємо його
    fanState = true;
    digitalWrite(fanPin, LOW); // LOW = Увімкнено
    
    // Переналаштовуємо таймер на час РОБОТИ
    timerAlarmWrite(fanTimer, TIME_WORK_SEC * 1000000ULL, true);
  } else {
    // Якщо вентилятор працював -> вимикаємо його
    fanState = false;
    digitalWrite(fanPin, HIGH); // HIGH = Вимкнено
    
    // Переналаштовуємо таймер на час ВІДПОЧИНКУ
    timerAlarmWrite(fanTimer, TIME_IDLE_SEC * 1000000ULL, true);
  }
}

void setup() {
  Serial.begin(115200);
  
  // Ініціалізація піна (старт з ВИМКНЕНОГО стану HIGH)
  digitalWrite(fanPin, HIGH);
  pinMode(fanPin, OUTPUT);

  Serial.println("\n==============================================");
  Serial.println("[СИСТЕМА] Старт незалежного таймера вентилятора");
  Serial.printf("[НАЛАШТУВАННЯ] Робота: %d сек, Пауза: %d сек\n", TIME_WORK_SEC, TIME_IDLE_SEC);
  Serial.println("==============================================\n");

  // 1. Ініціалізуємо таймер 0
  // Прескалер 80 ділить тактову частоту ESP32 (80 МГц) до 1 МГц 
  // Це означає, що 1 "тік" таймера = 1 мікросекунда.
  fanTimer = timerBegin(0, 80, true);

  // 2. Прив'язуємо функцію обробки переривання
  timerAttachInterrupt(fanTimer, &onTimer, true);

  // 3. Задаємо початковий час до першого спрацьовування (час відпочинку)
  // Множимо секунди на 1 000 000, щоб перевести в мікросекунди
  timerAlarmWrite(fanTimer, TIME_IDLE_SEC * 1000000ULL, true);

  // 4. Запускаємо таймер
  timerAlarmEnable(fanTimer);
}

void loop() {
  // Функція loop() порожня і вільна для будь-яких інших завдань
  // Таймер керує реле у фоновому режимі на рівні заліза мікроконтролера
}