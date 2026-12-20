# Розрахунки частотоміра

## 1. Кварц і час вимірювання

- Навантаження кварцу за паразитної ємності 3 пФ - (22 × 22) / (22 + 22) + 3 = **14 пФ**.
- CD4060, вихід Q14 - 32 768 / 2¹⁴ = **2 Гц**.
- CD4013 - 2 / 2 / 2 = **0,5 Гц**.
- Період GATE - 1 / 0,5 = **2 с**.
- Рахунок і пауза - по 2 / 2 = **1 с**.

## 2. Гістерезис 74HC14

- Пороги моделі - 2,9 В і 2,1 В.
- Ширина гістерезису - 2,9 − 2,1 = **0,8 В**.
- Синус зі зміщенням 2,5 В та амплітудою 2 В - від 0,5 до 4,5 В.

Для повторного перемикання сигнал має перетнути протилежний поріг.

## 3. Діапазони та переповнення

| Режим | Кількість відліків за 1 с | Найбільший показ | Переповнення |
|---|---|---|---|
| ×1 | N ≈ f × 1 с | 9 999 Гц | 10 000 Гц |
| ×10 | N ≈ (f / 10) × 1 с | 9 999 × 10 = 99 990 Гц | 100 000 Гц |

Приклад для CD4017 - 25 000 / 10 = 2 500 відліків → **25.00 кГц**.

## 4. Логічні функції

Риска над сигналом - НЕ, ∧ - І, ∨ - АБО.

### 4.1. Вибір діапазону та дозвіл рахунку

F - вхідні імпульси, F10 - після ділення на 10, S - стан SW1.

$$
\mathrm{COUNT}_{\mathrm{CLK}} = (\mathrm{F} \land \mathrm{GATE} \land \overline{\mathrm{S}}) \lor (\mathrm{F10} \land \mathrm{GATE} \land \mathrm{S})
$$

$$
\mathrm{F}_{\mathrm{SEL}} = (\mathrm{F} \land \overline{\mathrm{S}}) \lor (\mathrm{F10} \land \mathrm{S})
$$

$$
\mathrm{DP} = \mathrm{S}
$$

[Схема Digital](1.%20Range%20Selection%20and%20Count%20Enable/1.1%20Circuit%20-%20Range%20Selection%20and%20Count%20Enable.dig) · [Таблиця істинності](1.%20Range%20Selection%20and%20Count%20Enable/1.2%20Truth%20Table%20-%20Range%20Selection%20and%20Count%20Enable.png)

Карти Карно

- [Вибір сигналу](1.%20Range%20Selection%20and%20Count%20Enable/1.3%20Karnaugh%20Map%20-%20Signal%20Selection.png) (F_SEL)
- [Імпульси для лічильника](1.%20Range%20Selection%20and%20Count%20Enable/1.4%20Karnaugh%20Map%20-%20Counter%20Pulses.png) (COUNT_CLK)
- [Десяткова крапка](1.%20Range%20Selection%20and%20Count%20Enable/1.5%20Karnaugh%20Map%20-%20Decimal%20Point.png) (DP)

[Формули першої схеми](1.%20Range%20Selection%20and%20Count%20Enable/1.6%20Minimized%20Formulas%20-%20Range%20Selection%20and%20Count%20Enable.png) · [Результат тесту](1.%20Range%20Selection%20and%20Count%20Enable/1.7%20Test%20Result%20-%20Range%20Selection%20and%20Count%20Enable.png)

### 4.2. Фіксація показів і скидання лічильників

G_PREV і LE_PREV - попередні значення GATE і LE_P.

$$
\mathrm{LE}_{\mathrm{P}} = \overline{\mathrm{GATE}} \land \mathrm{G}_{\mathrm{PREV}}
$$

$$
\mathrm{LE}_{\mathrm{N}} = \mathrm{GATE} \lor \overline{\mathrm{G}_{\mathrm{PREV}}}
$$

$$
\mathrm{RST}_{\mathrm{P}} = (\mathrm{GATE} \land \mathrm{LE}_{\mathrm{PREV}}) \lor (\overline{\mathrm{G}_{\mathrm{PREV}}} \land \mathrm{LE}_{\mathrm{PREV}})
$$

Спочатку фіксуємо показ, щоб скидання не записало на табло нулі.

[Схема Digital](2.%20Display%20Latch%20and%20Counter%20Reset/2.1%20Circuit%20-%20Display%20Latch%20and%20Counter%20Reset.dig) · [Таблиця істинності](2.%20Display%20Latch%20and%20Counter%20Reset/2.2%20Truth%20Table%20-%20Display%20Latch%20and%20Counter%20Reset.png) · [Формули](2.%20Display%20Latch%20and%20Counter%20Reset/2.6%20Minimized%20Formulas%20-%20Display%20Latch%20and%20Counter%20Reset.png) · [Результат тесту](2.%20Display%20Latch%20and%20Counter%20Reset/2.7%20Test%20Result%20-%20Display%20Latch%20and%20Counter%20Reset.png)

Карти Карно

- [Імпульс фіксації показів](2.%20Display%20Latch%20and%20Counter%20Reset/2.3%20Karnaugh%20Map%20-%20Display%20Latch%20Pulse.png) (LE_P)
- [Інверсний імпульс фіксації](2.%20Display%20Latch%20and%20Counter%20Reset/2.4%20Karnaugh%20Map%20-%20Inverted%20Latch%20Pulse.png) (LE_N)
- [Імпульс скидання лічильників](2.%20Display%20Latch%20and%20Counter%20Reset/2.5%20Karnaugh%20Map%20-%20Counter%20Reset%20Pulse.png) (RST_P)

### 4.3. Скидання декадного лічильника

10₁₀ = 1010₂ → Q3 = 1, Q1 = 1.

$$
\mathrm{CLR}_{\mathrm{ALL}} = (\mathrm{Q1} \land \mathrm{Q3}) \lor \mathrm{RST}
$$

$$
\mathrm{R10} = \mathrm{Q1} \land \mathrm{Q3}
$$

[Схема Digital](3.%20Decade%20Counter%20Reset/3.1%20Circuit%20-%20Decade%20Counter%20Reset.dig) · [Таблиця істинності](3.%20Decade%20Counter%20Reset/3.2%20Truth%20Table%20-%20Decade%20Counter%20Reset.png) · [Формули](3.%20Decade%20Counter%20Reset/3.5%20Minimized%20Formulas%20-%20Decade%20Counter%20Reset.png) · [Результат тесту](3.%20Decade%20Counter%20Reset/3.6%20Test%20Result%20-%20Decade%20Counter%20Reset.png)

Карти Карно - [R10](3.%20Decade%20Counter%20Reset/3.3%20Karnaugh%20Map%20-%20Number%2010%20Detection.png), [CLR_ALL](3.%20Decade%20Counter%20Reset/3.4%20Karnaugh%20Map%20-%20Master%20Reset.png)

## 5. Тривалість імпульсів 74HC123

- R3 = R4 = 22 кОм, C3 = C4 = 100 нФ.
- t(LE) ≈ t(RST) ≈ 0,45 × 22 000 × 100 × 10⁻⁹ с = **0,99 мс**.
- Разом - 2 × 0,99 = **1,98 мс** із 1 000 мс паузи.

## 6. Тестовий генератор NE555 у Falstad

- Rₐ = 10 кОм, Rᵦ = 68 кОм, C = 10 нФ.
- f ≈ 1 / [ln(2) × (10 000 + 2 × 68 000) × 10⁻⁸] ≈ **988 Гц**.

## 7. Похибка ±1 відлік

Δf = ±K / T, де K = 1 або 10, T = 1 с. Відносна похибка δ = |Δf| / f × 100 %.

| Частота | Режим | Δf | δ |
|---|---|---|---|
| 940 Гц | ×1 | ±1 Гц | 0,106 % |
| 1 000 Гц | ×1 | ±1 Гц | 0,100 % |
| 25 000 Гц | ×10 | ±10 Гц | 0,040 % |
| 99 990 Гц | ×10 | ±10 Гц | 0,010 % |

Окремо для кварцу з допуском ±20 ppm на 25 000 Гц - ±25 000 × 20 × 10⁻⁶ = **±0,5 Гц**.

## 8. Оцінка струму при 5 В

| Елемент | Розрахунок | Струм |
|---|---|---|
| Один сегмент | (4,2 − 2,95) / 330 | 3,8 мА |
| Десяткова крапка | (5 − 2,95) / 330 | 6,2 мА |
| Підтяжка SW1 | 5 / 10 000 | 0,5 мА |
| Індикатор OVF | (5 − 1,9) / (500 + 330) | 3,7 мА |
| Мікросхеми | Прийнято для оцінки | 15 мА |

- 28 сегментів, крапка й OVF - 28 × 3,8 + 6,2 + 0,5 + 3,7 + 15 = **131,8 мА**.
- За 6,7 мА на сегмент і крапку - 29 × 6,7 + 0,5 + 3,7 + 15 = **213,5 мА**.
- Ліміт блока живлення - **300 мА**.
