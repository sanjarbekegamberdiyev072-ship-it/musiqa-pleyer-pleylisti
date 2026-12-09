# Musiqa pleyer pleylisti

Doiraviy pleylist: keyingi/oldingi trek, aralashtirish, qo'shish va o'chirish.
C++ da `vector` + joriy indeks asosida yozilgan konsol dasturi.

## Qanday ishga tushiriladi

```
g++ main.cpp -o pleyer
./pleyer
```

CLion'da shunchaki ▶ tugmasini bosish yetarli.

## Buyruqlar

- `qosh <nom>` - oxiriga trek qo'shadi
- `ochir <nom>` - trekni o'chiradi
- `keyingi` / `oldingi` - joriy trekni almashtiradi
- `aralashtir` - treklar tartibini tasodifiy qiladi
- `rejim 1|2|3` - doiraviy / bitta trekni takrorlash / takrorlamaslik
- `korsat` - pleylistni ko'rsatadi
- `chiqish` - dasturdan chiqadi

## Namuna

```
qosh A, qosh B, qosh C   -> joriy: A
keyingi x3               -> B, C, A
oldingi                  -> C
ochir C                  -> joriy: A
```

## Nima uchun shunday?

- **Doiraviy yurish:** `(i + 1) % n` bilan oxirgidan keyin yana boshiga o'tiladi.
- **Aralashtirish:** Fisher-Yates algoritmi, murakkabligi O(n). Belgilangan urug'
  (`mt19937(42)`) tufayli test natijasi har gal bir xil chiqadi.
- **O'chirish:** joriy trek o'chirilganda indeks alohida to'g'rilanadi.

## Nimani o'rgandim

Vektor bilan ishlash, sinflar, doiraviy indekslash, Fisher-Yates algoritmi,
chekka holatlarni (bo'sh pleylist, bitta trek) testlash.