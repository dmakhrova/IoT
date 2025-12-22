# IoT
Internet of Things project
# Smart Plant Watering System (Arduino Uno)

Умная система полива растений с таймером насоса и имитацией IoT-уведомлений.  
Работает в Tinkercad.

## Схема подключения (Tinkercad)

![Tinkercad Circuit](https://raw.githubusercontent.com/dmakhrova/IoT/main/circuit.png)

> 💡 **Пины**:  
> - Датчик влажности → `A0`  
> - Насос (через транзистор) → `D9`  
> - Красный LED → `D6`  
> - Зелёный LED → `D7`  
> - **Жёлтый LED (уведомления)** → `D8`

## Функции
- Защита от залипания насоса (полив 5 сек)  
- Гистерезис (пороги: сухо < 500, влажно > 650)  
- Имитация Telegram-уведомлений через Serial + жёлтый LED  

## Как запустить
1. Собрать схему в [Tinkercad Circuits](https://www.tinkercad.com/circuits)  
2. Загрузить `smart_plant_watering.ino` → Start Simulation  
3. Менять влажность датчика вручную → наблюдать за LED и Serial Monitor
