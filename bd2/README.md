# APL121 - Бие даалт 2

## Topic 13 - Weather Diary

## 1. Төслийн зорилго

Өдөр бүрийн цаг агаарын мэдээллийг бүртгэх,
хадгалах, хайх, эрэмбэлэх болон температурын
статистик мэдээлэл гаргах консол программ.

## 2. Бие даалт 1-ээс нэмэгдсэн боломжууд

Winter Cold программыг өргөжүүлж:

- Struct болон struct-ийн массив ашигласан.
- 366 хүртэлх өдрийн мэдээлэл бүртгэнэ.
- Огноогоор Linear Search хайлт хийнэ.
- Температураар Bubble Sort эрэмбэлэлт хийнэ.
- Хамгийн хүйтэн 3 өдрийг харуулна.
- Рекурс ашиглан сарын дундаж температур бодно.
- Celsius температурыг Fahrenheit руу хөрвүүлнэ.
- Температурт тохирсон хувцаслах зөвлөгөө өгнө.
- Өгөгдлийг файлд хадгалж, дахин ачаална.
- Буруу оролтыг шалгана.

## 3. Ажиллуулах заавар

Программчлалын хэл: C (C11)

Repository-ийн үндсэн хавтаснаас ажиллуулна.

```bash
gcc -std=c11 -Wall -Wextra -pedantic bd2/main.c -o /tmp/weather_diary
/tmp/weather_diary
```

## 4. Үндсэн цэс

```text
=== WEATHER DIARY ===
1. Add a day
2. Show all days
3. Search by date
4. Sort by temperature
5. Show coldest days
6. Monthly average
7. Save data
0. Exit
```

## 5. Жишээ гаралт

```text
Record found!
Date: 2026-12-06
Temperature: -20.0 C
Fahrenheit: -4.0 F
Cold - Winter jacket and gloves
Wind speed: 3.0 m/s
Note: Clear
```

Сарын дундаж температур:

```text
=== MONTHLY AVERAGE ===
Month: 2026-12
Total days: 4
Average temperature: -22.5 C
```

## 6. Техникийн 9 шаардлага

| No | Шаардлага | Хэрэгжүүлсэн хэсэг |
|---|---|---|
| 1 | Struct ба struct-ийн массив | Weather, days[MAX_DAYS] |
| 2 | 5-аас дээш функц, прототип, main 40 мөрөөс хэтрэхгүй | main болон 16 функцийн прототип |
| 3 | Switch ба давталттай цэс | main(), showMenu() |
| 4 | string.h-ийн 2-оос дээш функц | strcmp(), strcpy(), addDay() |
| 5 | Хайлт ба эрэмбэлэлт | searchByDate(), sortByTemperature() |
| 6 | Рекурсив функц | monthlySum() |
| 7 | Заагчаар дамжуулж өөрчлөх | addDay(), monthlySum(), readNumber() |
| 8 | Файлаас унших, хадгалах | loadData(), saveData() |
| 9 | Буруу оролт шалгах | isValidDate(), readLine(), readNumber(), readChoice(), addDay() |

## 7. Алгоритмын дизайн

Flowgorithm дээр үндсэн цэс, мэдээлэл нэмэх,
бүх мэдээллийг харуулах болон Linear Search
функцийг дүрсэлсэн.

4-7 дугаар сонголтын бүрэн ажиллагааг
C программ дээр хэрэгжүүлсэн.

- [Flowgorithm файл](design.fprg)
- [Үндсэн блок схем](design.png)
- [Linear Search](searchByDate.png)

## 8. Төслийн файлууд

- main.c - Үндсэн программ
- design.fprg - Flowgorithm алгоритм
- design.png - Үндсэн блок схем
- searchByDate.png - Хайлтын алгоритм
- data/weather.txt - Өгөгдлийн файл
- tests.md - Тестийн тайлан
- README.md - Төслийн танилцуулга
- AI_LOG.md - AI ашиглалтын тэмдэглэл

## 9. Тестийн үр дүн

Программ алдаа, анхааруулгагүй хөрвүүлэгдсэн.
Тестийн дэлгэрэнгүй үр дүнг tests.md файлаас харна.

## 10. Хамгаалалтын бичлэг

Бичлэгийн холбоосыг хамгаалалтын бичлэг
бэлэн болсны дараа нэмнэ.
