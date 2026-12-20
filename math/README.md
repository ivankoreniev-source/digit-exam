# Логіка частотоміра

[Розрахунки й формули](Frequency%20Counter%20Calculations.md) · [Головний README](../README.md)

## 1. Вибір діапазону та дозвіл рахунку

За `S = 0` схема вибирає прямий сигнал `F`, за `S = 1` - поділений на 10 сигнал `F10` і вмикає десяткову крапку `DP`. Вибраний сигнал `F_SEL` проходить на лічильники лише за `GATE = 1`.

[Схема Digital](1.%20Range%20Selection%20and%20Count%20Enable/1.1%20Circuit%20-%20Range%20Selection%20and%20Count%20Enable.dig) · [Таблиця істинності](1.%20Range%20Selection%20and%20Count%20Enable/1.2%20Truth%20Table%20-%20Range%20Selection%20and%20Count%20Enable.png) · [Формули](1.%20Range%20Selection%20and%20Count%20Enable/1.6%20Minimized%20Formulas%20-%20Range%20Selection%20and%20Count%20Enable.png) · [Результат тесту](1.%20Range%20Selection%20and%20Count%20Enable/1.7%20Test%20Result%20-%20Range%20Selection%20and%20Count%20Enable.png)

Карти Карно - [F_SEL](1.%20Range%20Selection%20and%20Count%20Enable/1.3%20Karnaugh%20Map%20-%20Signal%20Selection.png), [COUNT_CLK](1.%20Range%20Selection%20and%20Count%20Enable/1.4%20Karnaugh%20Map%20-%20Counter%20Pulses.png), [DP](1.%20Range%20Selection%20and%20Count%20Enable/1.5%20Karnaugh%20Map%20-%20Decimal%20Point.png)

## 2. Фіксація показів і скидання лічильників

Коли `GATE` змінюється з 1 на 0, виникає імпульс фіксації `LE_P`. Його інверсний сигнал `LE_N` на цей час дорівнює нулю. Після завершення фіксації імпульс `RST_P` скидає лічильники. Попередній показ залишається на табло.

`G_PREV` і `LE_PREV` - попередні значення GATE та LE_P. Вони дають змогу виявити спад сигналу. Модель перевіряє порядок подій, а тривалість імпульсів 74HC123 визначають резистори й конденсатори.

[Схема Digital](2.%20Display%20Latch%20and%20Counter%20Reset/2.1%20Circuit%20-%20Display%20Latch%20and%20Counter%20Reset.dig) · [Таблиця істинності](2.%20Display%20Latch%20and%20Counter%20Reset/2.2%20Truth%20Table%20-%20Display%20Latch%20and%20Counter%20Reset.png) · [Формули](2.%20Display%20Latch%20and%20Counter%20Reset/2.6%20Minimized%20Formulas%20-%20Display%20Latch%20and%20Counter%20Reset.png) · [Результат тесту](2.%20Display%20Latch%20and%20Counter%20Reset/2.7%20Test%20Result%20-%20Display%20Latch%20and%20Counter%20Reset.png)

Карти Карно - [LE_P](2.%20Display%20Latch%20and%20Counter%20Reset/2.3%20Karnaugh%20Map%20-%20Display%20Latch%20Pulse.png), [LE_N](2.%20Display%20Latch%20and%20Counter%20Reset/2.4%20Karnaugh%20Map%20-%20Inverted%20Latch%20Pulse.png), [RST_P](2.%20Display%20Latch%20and%20Counter%20Reset/2.5%20Karnaugh%20Map%20-%20Counter%20Reset%20Pulse.png)

## 3. Скидання декадного лічильника

Після 9 (1001₂) наступне число - 10 (1010₂). Саме тоді під час рахунку від нуля біти `Q3` і `Q1` уперше одночасно дорівнюють 1. Сигнал `R10` виявляє цей стан. Загальне скидання `CLR_ALL` спрацьовує за `R10 = 1` або за зовнішнім сигналом `RST = 1`.

У CD40110 перехід від 9 до 0 відбувається всередині мікросхеми. Q3 і Q1 - біти навчальної моделі, окремих виводів для них на корпусі немає.

[Схема Digital](3.%20Decade%20Counter%20Reset/3.1%20Circuit%20-%20Decade%20Counter%20Reset.dig) · [Таблиця істинності](3.%20Decade%20Counter%20Reset/3.2%20Truth%20Table%20-%20Decade%20Counter%20Reset.png) · [Формули](3.%20Decade%20Counter%20Reset/3.5%20Minimized%20Formulas%20-%20Decade%20Counter%20Reset.png) · [Результат тесту](3.%20Decade%20Counter%20Reset/3.6%20Test%20Result%20-%20Decade%20Counter%20Reset.png)

Карти Карно - [R10](3.%20Decade%20Counter%20Reset/3.3%20Karnaugh%20Map%20-%20Number%2010%20Detection.png), [CLR_ALL](3.%20Decade%20Counter%20Reset/3.4%20Karnaugh%20Map%20-%20Master%20Reset.png)
