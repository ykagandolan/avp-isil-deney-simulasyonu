# Isıl Deneyler Laboratuvar Simülasyonu (C)

Bursa Teknik Üniversitesi, Bilgisayar Mühendisliği bölümü, **Algoritmalar ve Programlama** dersi için hazırlanmış proje ödevi (2026-2027 Güz Dönemi).

Program, bir malzeme mühendisinin laboratuvarda **8 farklı malzeme** üzerinde yaptığı **9 ısıl deneyi** konsolda simüle eder. Kullanıcı deneyi seçer, gerekli değerleri girer ve program hesabı her malzeme için ayrı ayrı yapıp sonuçları bir "deney tutanağı" olarak yazdırır. Her deneyin sonunda en yüksek ve en düşük sonucu veren malzeme de gösterilir.

## Hazırlayan

| | |
|---|---|
| Ad Soyad | Yusuf Kağan DOLAN |
| Öğrenci No | 25360859067 |
| Şube | 1. Şube |
| Çalışma şekli | Bireysel |

## Deneyler

| No | Deney | Girdiler | Çıktı | Formül |
|---|---|---|---|---|
| 1 | Isı Miktarı | m, ΔT | Q (J) | Q = m·c·ΔT |
| 2 | Sıcaklık Değişimi | Q, m | ΔT (°C) | ΔT = Q / (m·c) |
| 3 | Kütle Ölçüm | V | m (kg) | m = ρ·V |
| 4 | Isı Sığası | V | C (J/K) | C = ρ·V·c |
| 5 | Boyca Uzama | L₀, ΔT | ΔL (mm), L (m) | ΔL = L₀·α·ΔT |
| 6 | Hacimce Genleşme | V₀, ΔT | ΔV (cm³) | ΔV = V₀·3α·ΔT |
| 7 | Isı İletimi | A, d, T₁, T₂ | P (W) | P = k·A·(T₁−T₂)/d |
| 8 | Isıtıcı Süresi | m, ΔT, P | t (s ve dk:sn) | t = m·c·ΔT / P |
| 9 | Isıl Denge (Kalorimetre) | m₁, T₁, m₂, T₂ | T_son (°C) | T_son = (m₁cT₁ + m₂c_suT₂) / (m₁c + m₂c_su) |

Malzemeler: Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam.

## Derleme ve Çalıştırma

GCC (MinGW) ile:

```bash
gcc main.c -o deney
./deney          # Windows'ta: deney.exe
```

Dev-C++, Code::Blocks veya VS Code ile de `main.c` dosyası açılıp derlenebilir. Türkçe karakterlerin düzgün görünmesi için dosya **UTF-8** olarak kaydedilmelidir. Program Windows'ta açılırken `chcp 65001` komutunu kendisi çalıştırır.

## Kullanım

1. Program açılınca mühendisin adı soyadı ve laboratuvar sicil numarası girilir.
2. Menüden 1-9 arası bir deney seçilir.
3. İstenen değerler girilir; sonuçlar 8 malzeme için tutanak halinde yazdırılır.
4. Enter'a basınca menüye dönülür. `0` girilince oturum özeti yazdırılıp program kapanır.

Örnek çıktı (m = 1 kg, ΔT = 10 °C):

```
================== DENEY TUTANAĞI ==================
Mühendis  : Yusuf Kağan DOLAN
Sicil No  : 25360859067
Deney 1   : Isı Miktarı (m = 1.00 kg, ΔT = 10.00 °C)
------------------------------------------------------------
Alüminyum  : Q =      9000.00 J  (cisim ısı aldı)
Bakır      : Q =      3850.00 J  (cisim ısı aldı)
Demir      : Q =      4500.00 J  (cisim ısı aldı)
Gümüş      : Q =      2350.00 J  (cisim ısı aldı)
Altın      : Q =      1290.00 J  (cisim ısı aldı)
Kurşun     : Q =      1280.00 J  (cisim ısı aldı)
Titanyum   : Q =      5230.00 J  (cisim ısı aldı)
Cam        : Q =      8400.00 J  (cisim ısı aldı)
------------------------------------------------------------
En yüksek : Alüminyum (9000.00 J)
En düşük  : Kurşun (1280.00 J)
```

Diğer ekran görüntüleri `ekran_goruntuleri/` klasöründedir.

## Ödevdeki Kurallar ve Koddaki Karşılıkları

- **Paralel diziler, struct yok:** Malzeme adları `const char *malzemeler[8]`, özellikler dört ayrı `double` dizide tutulur.
- **Pointer aritmetiği:** Dizi elemanlarına sadece `*(c + i)` şeklinde erişilir, kodda `c[i]` kullanımı yoktur.
- **Her deney ayrı fonksiyonda:** Diziler ve kullanıcı değerleri fonksiyonlara pointer olarak gönderilir.
- **Dinamik bellek:** Her deneyde 8 elemanlı sonuç dizisi `malloc` ile ayrılır, `NULL` kontrolü yapılır, yazdırmadan sonra `free` ile bırakılır.
- **Ortak en büyük / en küçük fonksiyonu:** `enBuyukEnKucuk(...)` tüm deneylerde kullanılır. Eşitlikte indisi küçük malzeme yazılır.
- **Ternary ile mutlak değer:** Negatif kütle, uzunluk, alan, hacim, kalınlık ve güç `if`/`fabs` kullanılmadan `?:` ile pozitife çevrilir.
- **Sıfıra bölme kontrolü:** Deney 2'de m = 0, Deney 7'de d = 0, Deney 8'de P = 0 ve Deney 9'da m₁ = m₂ = 0 girilirse uyarı verilip değer yeniden istenir.
- **Menü kontrolü:** Menü dışı seçimde (örn. 12, -3) ve harf girişinde uyarı verilir.

- ## Yararlanılan Kaynaklar

- Algoritmalar ve Programlama Proje Ödevi Dokümanı
- Claude (kodlama, hata çözümü ve test desteği)


## Dosyalar

```
main.c               -> programın kaynak kodu
README.md            -> bu dosya
ekran_goruntuleri/   -> program çıktılarının görselleri
```
