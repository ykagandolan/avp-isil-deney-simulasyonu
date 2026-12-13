/*
 * Algoritmalar ve Programlama - Proje Ödevi (2026-2027 Güz)
 * Konu    : Isıl Deneyler Laboratuvar Simülasyonu
 * Yazan   : Yusuf Kağan DOLAN - 25360859067 - 1. Şube
 *
 * Program bir malzeme mühendisinin laboratuvarda 8 farklı malzeme
 * üzerinde yaptığı ısıl deneyleri konsolda simüle eder.
 * Tüm birimler SI'dır (kg, m, s, J, W, K). Sıcaklıklar °C girilir,
 * sıcaklık farkı için 1 °C = 1 K kabul edilir.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define DENEY_SAYISI 9
#define C_SU 4186.0          /* suyun özgül ısısı (J/kg.K) */
#define ISIM_GENISLIGI 10    /* malzeme adları yazdırılırken kullanılan genişlik */

/* ---------------- Fonksiyon prototipleri ---------------- */

/* yardımcı fonksiyonlar */
void bufferTemizle(void);
double sayiAl(const char *mesaj);
int tamSayiAl(const char *mesaj);
double pozitifYap(double deger);
double sifirOlmayanAl(const char *mesaj, const char *uyari);
void isimYazdir(const char *isim, int genislik);
void cizgiCiz(void);
void tutanakBasligi(const char *ad, const char *sicil);
void menuYazdir(void);
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis,
                    const char **isimler, const char *birim);

/* deney fonksiyonları */
void isiMiktariDeneyi(const char *ad, const char *sicil, const char **isimler,
                      const double *c, const double *m, const double *dT);
void sicaklikDegisimiDeneyi(const char *ad, const char *sicil, const char **isimler,
                            const double *c, const double *Q, const double *m);
void kutleOlcumDeneyi(const char *ad, const char *sicil, const char **isimler,
                      const double *ro, const double *V);
void isiSigasiDeneyi(const char *ad, const char *sicil, const char **isimler,
                     const double *ro, const double *c, const double *V);
void boycaUzamaDeneyi(const char *ad, const char *sicil, const char **isimler,
                      const double *alfa, const double *L0, const double *dT);
void hacimceGenlesmeDeneyi(const char *ad, const char *sicil, const char **isimler,
                           const double *alfa, const double *V0, const double *dT);
void isiIletimiDeneyi(const char *ad, const char *sicil, const char **isimler,
                      const double *k, const double *A, const double *d,
                      const double *T1, const double *T2);
void isiticiSuresiDeneyi(const char *ad, const char *sicil, const char **isimler,
                         const double *c, const double *m, const double *dT,
                         const double *P);
void isilDengeDeneyi(const char *ad, const char *sicil, const char **isimler,
                     const double *c, const double *m1, const double *T1,
                     const double *m2, const double *T2);

/* ======================================================== */

int main(void)
{
#ifdef _WIN32
    /* Windows konsolunda Türkçe karakterlerin düzgün görünmesi için */
    system("chcp 65001 > nul");
#endif

    /* Malzeme verileri (Bölüm 2.0'daki sırayla, 0 = Alüminyum ... 7 = Cam) */
    const char *malzemeler[MALZEME_SAYISI] = {
        "Alüminyum", "Bakır", "Demir", "Gümüş",
        "Altın", "Kurşun", "Titanyum", "Cam"
    };
    double ozgulIsi[MALZEME_SAYISI]  = {900, 385, 450, 235, 129, 128, 523, 840};          /* J/kg.K */
    double ozkutle[MALZEME_SAYISI]   = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500}; /* kg/m^3 */
    double uzamaKats[MALZEME_SAYISI] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6}; /* 1/K */
    double iletkenlik[MALZEME_SAYISI] = {237, 401, 80, 429, 318, 35, 22, 1.0};           /* W/m.K */

    const char *deneyAdlari[DENEY_SAYISI] = {
        "Isı Miktarı", "Sıcaklık Değişimi", "Kütle Ölçüm", "Isı Sığası",
        "Boyca Uzama", "Hacimce Genleşme", "Isı İletimi", "Isıtıcı Süresi",
        "Isıl Denge (Kalorimetre)"
    };

    char ad[60];
    char sicil[30];
    int secim;
    int toplamDeney = 0;
    int deneySayaci[DENEY_SAYISI + 1] = {0};  /* her deneyden kaç kez yapıldığı */
    int i;

    /* kullanıcıdan alınacak değerler */
    double m, dT, Q, V, L0, A, d, T1, T2, P, m1, m2;

    printf("************************************************\n");
    printf("*   ISIL DENEYLER LABORATUVARI SİMÜLASYONU     *\n");
    printf("************************************************\n\n");

    /* mühendis bilgileri - boş bırakılırsa tekrar sorulur */
    do {
        printf("Mühendisin adı soyadı      : ");
        if (fgets(ad, sizeof(ad), stdin) == NULL)
            return 0;
        *(ad + strcspn(ad, "\n")) = '\0';   /* sondaki enter karakterini sil */
    } while (strlen(ad) == 0);

    do {
        printf("Laboratuvar sicil numarası : ");
        if (fgets(sicil, sizeof(sicil), stdin) == NULL)
            return 0;
        *(sicil + strcspn(sicil, "\n")) = '\0';
    } while (strlen(sicil) == 0);

    printf("\nHoş geldiniz, %s. Laboratuvar hazır.\n", ad);

    /* ana menü döngüsü */
    while (1) {
        menuYazdir();
        secim = tamSayiAl("Seçiminiz (0-9): ");

        /* menü dışı seçimde uyarı verip tekrar soruyoruz */
        while (secim < 0 || secim > 9) {
            printf("  ! Uyarı: %d diye bir deney yok. 0 ile 9 arasında bir sayı giriniz.\n", secim);
            secim = tamSayiAl("Seçiminiz (0-9): ");
        }

        if (secim == 0)
            break;

        printf("\n>>> %d. %s Deneyi seçildi. Gerekli değerleri giriniz.\n", secim,
               *(deneyAdlari + secim - 1));

        switch (secim) {
        case 1:
            m = pozitifYap(sayiAl("Cismin kütlesi m (kg)          : "));
            dT = sayiAl("Sıcaklık değişimi ΔT (°C)      : ");
            isiMiktariDeneyi(ad, sicil, malzemeler, ozgulIsi, &m, &dT);
            break;

        case 2:
            Q = sayiAl("Cisme verilen ısı Q (J)        : ");
            m = sifirOlmayanAl("Cismin kütlesi m (kg)          : ",
                               "Kütle sıfır olamaz (sıfıra bölme hatası oluşur).");
            sicaklikDegisimiDeneyi(ad, sicil, malzemeler, ozgulIsi, &Q, &m);
            break;

        case 3:
            V = pozitifYap(sayiAl("Numunenin hacmi V (m³)         : "));
            kutleOlcumDeneyi(ad, sicil, malzemeler, ozkutle, &V);
            break;

        case 4:
            V = pozitifYap(sayiAl("Numunenin hacmi V (m³)         : "));
            isiSigasiDeneyi(ad, sicil, malzemeler, ozkutle, ozgulIsi, &V);
            break;

        case 5:
            L0 = pozitifYap(sayiAl("Çubuğun ilk boyu L0 (m)        : "));
            dT = sayiAl("Sıcaklık değişimi ΔT (°C)      : ");
            boycaUzamaDeneyi(ad, sicil, malzemeler, uzamaKats, &L0, &dT);
            break;

        case 6:
            V = pozitifYap(sayiAl("Cismin ilk hacmi V0 (m³)       : "));
            dT = sayiAl("Sıcaklık değişimi ΔT (°C)      : ");
            hacimceGenlesmeDeneyi(ad, sicil, malzemeler, uzamaKats, &V, &dT);
            break;

        case 7:
            A = pozitifYap(sayiAl("Levhanın alanı A (m²)          : "));
            d = sifirOlmayanAl("Levhanın kalınlığı d (m)       : ",
                               "Kalınlık sıfır olamaz (sıfıra bölme hatası oluşur).");
            T1 = sayiAl("Sıcak taraf sıcaklığı T1 (°C)  : ");
            T2 = sayiAl("Soğuk taraf sıcaklığı T2 (°C)  : ");
            isiIletimiDeneyi(ad, sicil, malzemeler, iletkenlik, &A, &d, &T1, &T2);
            break;

        case 8:
            m = pozitifYap(sayiAl("Cismin kütlesi m (kg)          : "));
            dT = sayiAl("İstenen sıcaklık artışı ΔT (°C): ");
            /* ısıtıcı soğutma yapamaz, negatif ΔT kabul edilmiyor */
            while (dT < 0) {
                printf("  ! Uyarı: Isıtıcı soğutma yapamaz, ΔT negatif olamaz.\n");
                dT = sayiAl("İstenen sıcaklık artışı ΔT (°C): ");
            }
            P = sifirOlmayanAl("Isıtıcının gücü P (W)          : ",
                               "Güç sıfır olamaz (sıfıra bölme hatası oluşur).");
            isiticiSuresiDeneyi(ad, sicil, malzemeler, ozgulIsi, &m, &dT, &P);
            break;

        case 9:
            m1 = pozitifYap(sayiAl("Malzeme parçasının kütlesi m1 (kg): "));
            T1 = sayiAl("Malzemenin sıcaklığı T1 (°C)      : ");
            m2 = pozitifYap(sayiAl("Suyun kütlesi m2 (kg)             : "));
            T2 = sayiAl("Suyun sıcaklığı T2 (°C)           : ");
            /* ikisi birden sıfırsa payda sıfır olur, iki kütle tekrar istenir */
            while (m1 == 0 && m2 == 0) {
                printf("  ! Uyarı: m1 ve m2 aynı anda sıfır olamaz (payda sıfır olur).\n");
                m1 = pozitifYap(sayiAl("Malzeme parçasının kütlesi m1 (kg): "));
                m2 = pozitifYap(sayiAl("Suyun kütlesi m2 (kg)             : "));
            }
            isilDengeDeneyi(ad, sicil, malzemeler, ozgulIsi, &m1, &T1, &m2, &T2);
            break;
        }

        toplamDeney++;
        *(deneySayaci + secim) += 1;

        printf("\nMenüye dönmek için Enter'a basınız...");
        bufferTemizle();
    }

    /* oturum özeti */
    printf("\n============= OTURUM ÖZETİ =============\n");
    printf("Mühendis      : %s\n", ad);
    printf("Sicil No      : %s\n", sicil);
    printf("Toplam deney  : %d\n", toplamDeney);
    for (i = 1; i <= DENEY_SAYISI; i++) {
        if (*(deneySayaci + i) > 0) {
            printf("  - ");
            isimYazdir(*(deneyAdlari + i - 1), 26);
            printf(": %d kez\n", *(deneySayaci + i));
        }
    }
    printf("========================================\n");
    printf("Laboratuvar kapatıldı. İyi çalışmalar!\n");

    return 0;
}

/* ================= YARDIMCI FONKSİYONLAR ================= */

/* klavye tamponunda kalan karakterleri satır sonuna kadar temizler */
void bufferTemizle(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

/* ekrana mesaj yazıp kullanıcıdan double bir sayı alır,
   harf gibi hatalı bir şey girilirse tekrar ister */
double sayiAl(const char *mesaj)
{
    double x;
    int okunan;

    printf("%s", mesaj);
    okunan = scanf("%lf", &x);
    while (okunan != 1) {
        if (okunan == EOF) {           /* giriş tamamen bittiyse programdan çık */
            printf("\nGiriş sonlandı, program kapatılıyor.\n");
            exit(0);
        }
        bufferTemizle();
        printf("  ! Hatalı giriş, lütfen bir sayı giriniz: ");
        okunan = scanf("%lf", &x);
    }
    bufferTemizle();
    return x;
}

/* menü seçimi için tam sayı alır */
int tamSayiAl(const char *mesaj)
{
    int x;
    int okunan;

    printf("%s", mesaj);
    okunan = scanf("%d", &x);
    while (okunan != 1) {
        if (okunan == EOF) {
            printf("\nGiriş sonlandı, program kapatılıyor.\n");
            exit(0);
        }
        bufferTemizle();
        printf("  ! Hatalı giriş, lütfen bir tam sayı giriniz: ");
        okunan = scanf("%d", &x);
    }
    bufferTemizle();
    return x;
}

/* Kütle, uzunluk, alan, hacim, kalınlık ve güç negatif olamaz.
   Ödevde bu iş için if ve fabs yasak olduğu için ternary operatör kullandım. */
double pozitifYap(double deger)
{
    printf("%s", (deger < 0) ? "  ! Uyarı: Bu değer negatif olamaz, mutlak değeri alındı.\n" : "");
    return (deger < 0) ? -deger : deger;
}

/* sıfıra bölmeye sebep olacak değerler için (m, d, P):
   önce negatifse pozitife çevirir, sıfırsa uyarı verip tekrar ister */
double sifirOlmayanAl(const char *mesaj, const char *uyari)
{
    double x = pozitifYap(sayiAl(mesaj));
    while (x == 0) {
        printf("  ! Uyarı: %s Tekrar giriniz.\n", uyari);
        x = pozitifYap(sayiAl(mesaj));
    }
    return x;
}

/* Türkçe harfler (ü, ş, ı gibi) UTF-8'de 2 bayt yer kapladığı için
   printf("%-10s") ile hizalama kayıyordu. Bu yüzden harfleri tek tek
   sayıp eksik kalan kısmı boşlukla dolduruyorum. */
void isimYazdir(const char *isim, int genislik)
{
    int harfSayisi = 0;
    const char *p = isim;

    while (*p != '\0') {
        /* 10xxxxxx şeklindeki baytlar bir önceki harfin devamı, onları saymıyoruz */
        if ((*p & 0xC0) != 0x80)
            harfSayisi++;
        p++;
    }

    printf("%s", isim);
    while (harfSayisi < genislik) {
        printf(" ");
        harfSayisi++;
    }
}

void cizgiCiz(void)
{
    printf("------------------------------------------------------------\n");
}

/* her deneyin başında basılan tutanak başlığı */
void tutanakBasligi(const char *ad, const char *sicil)
{
    printf("\n================== DENEY TUTANAĞI ==================\n");
    printf("Mühendis  : %s\n", ad);
    printf("Sicil No  : %s\n", sicil);
}

void menuYazdir(void)
{
    printf("\n================ DENEY MENÜSÜ ================\n");
    printf("  1. Isı Miktarı Deneyi\n");
    printf("  2. Sıcaklık Değişimi Deneyi\n");
    printf("  3. Kütle Ölçüm Deneyi\n");
    printf("  4. Isı Sığası Deneyi\n");
    printf("  5. Boyca Uzama Deneyi\n");
    printf("  6. Hacimce Genleşme Deneyi\n");
    printf("  7. Isı İletimi Deneyi\n");
    printf("  8. Isıtıcı Süresi Deneyi\n");
    printf("  9. Isıl Denge (Kalorimetre) Deneyi\n");
    printf("  0. Çıkış (oturum özeti)\n");
    printf("==============================================\n");
}

/* Sonuç dizisindeki en büyük ve en küçük değerin indisini bulur ve ekrana yazar.
   Karşılaştırma işaretli yapılır (-1280 > -9000). Eşitlikte > ve < kullandığım
   için ilk bulunan yani indisi küçük olan malzeme kalır. */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis,
                    const char **isimler, const char *birim)
{
    int i;

    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis))
            *maxIndis = i;
        if (*(sonuclar + i) < *(sonuclar + *minIndis))
            *minIndis = i;
    }

    cizgiCiz();
    printf("En yüksek : %s (%.2f %s)\n", *(isimler + *maxIndis), *(sonuclar + *maxIndis), birim);
    printf("En düşük  : %s (%.2f %s)\n", *(isimler + *minIndis), *(sonuclar + *minIndis), birim);
}

/* ===================== DENEY FONKSİYONLARI ===================== */

/* Deney 1: Q = m * c * ΔT */
void isiMiktariDeneyi(const char *ad, const char *sicil, const char **isimler,
                      const double *c, const double *m, const double *dT)
{
    int i, maxI, minI;
    const char *durum;
    double *sonuclar = (double *) malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("HATA: Bellek ayrılamadı, deney yapılamıyor!\n");
        return;
    }

    /* önce hesaplayıp diziye yazıyoruz */
    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuclar + i) = (*m) * (*(c + i)) * (*dT);

    if (*dT > 0)
        durum = "(cisim ısı aldı)";
    else if (*dT < 0)
        durum = "(cisim ısı verdi)";
    else
        durum = "(ısı alışverişi yok)";

    tutanakBasligi(ad, sicil);
    printf("Deney 1   : Isı Miktarı (m = %.2f kg, ΔT = %.2f °C)\n", *m, *dT);
    cizgiCiz();
    for (i = 0; i < MALZEME_SAYISI; i++) {
        isimYazdir(*(isimler + i), ISIM_GENISLIGI);
        printf(" : Q = %12.2f J  %s\n", *(sonuclar + i), durum);
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxI, &minI, isimler, "J");

    cizgiCiz();
    printf("Yorum: ");
    if (*dT > 0)
        printf("Sıcaklık arttığı için tüm cisimler dışarıdan ısı aldı (Q > 0).\n");
    else if (*dT < 0)
        printf("Sıcaklık düştüğü için tüm cisimler çevreye ısı verdi (Q < 0).\n");
    else
        printf("Sıcaklık değişmediği için ısı alışverişi olmadı.\n");
    printf("       Özgül ısısı büyük olan malzeme aynı ΔT için daha fazla ısı alışverişi yapar.\n");

    free(sonuclar);
}

/* Deney 2: ΔT = Q / (m * c) */
void sicaklikDegisimiDeneyi(const char *ad, const char *sicil, const char **isimler,
                            const double *c, const double *Q, const double *m)
{
    int i, maxI, minI;
    double *sonuclar = (double *) malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("HATA: Bellek ayrılamadı, deney yapılamıyor!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuclar + i) = (*Q) / ((*m) * (*(c + i)));

    tutanakBasligi(ad, sicil);
    printf("Deney 2   : Sıcaklık Değişimi (Q = %.2f J, m = %.2f kg)\n", *Q, *m);
    cizgiCiz();
    for (i = 0; i < MALZEME_SAYISI; i++) {
        isimYazdir(*(isimler + i), ISIM_GENISLIGI);
        printf(" : ΔT = %10.2f °C\n", *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxI, &minI, isimler, "°C");

    cizgiCiz();
    printf("Yorum: ");
    if (*Q > 0)
        printf("Cisimlere ısı verildiği için sıcaklıkları arttı.\n");
    else if (*Q < 0)
        printf("Cisimlerden ısı çekildiği için sıcaklıkları düştü.\n");
    else
        printf("Isı verilmediği için sıcaklık değişmedi.\n");
    printf("       Özgül ısısı küçük olan malzemenin (örn. Kurşun) sıcaklığı daha çok değişir.\n");

    free(sonuclar);
}

/* Deney 3: m = ρ * V */
void kutleOlcumDeneyi(const char *ad, const char *sicil, const char **isimler,
                      const double *ro, const double *V)
{
    int i, maxI, minI;
    double *sonuclar = (double *) malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("HATA: Bellek ayrılamadı, deney yapılamıyor!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuclar + i) = (*(ro + i)) * (*V);

    tutanakBasligi(ad, sicil);
    printf("Deney 3   : Kütle Ölçüm (V = %g m³)\n", *V);
    cizgiCiz();
    for (i = 0; i < MALZEME_SAYISI; i++) {
        isimYazdir(*(isimler + i), ISIM_GENISLIGI);
        printf(" : m = %12.2f kg\n", *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxI, &minI, isimler, "kg");

    cizgiCiz();
    printf("Yorum: Hacimler aynı olduğu için kütle sadece özkütleye bağlıdır.\n");
    printf("       Özkütlesi en büyük olan malzeme en ağır numuneyi verir.\n");

    free(sonuclar);
}

/* Deney 4: C = ρ * V * c  (önce kütle bulunur, sonra ısı sığası) */
void isiSigasiDeneyi(const char *ad, const char *sicil, const char **isimler,
                     const double *ro, const double *c, const double *V)
{
    int i, maxI, minI;
    double kutle;
    double *sonuclar = (double *) malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("HATA: Bellek ayrılamadı, deney yapılamıyor!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        kutle = (*(ro + i)) * (*V);              /* önce kütle */
        *(sonuclar + i) = kutle * (*(c + i));    /* sonra ısı sığası */
    }

    tutanakBasligi(ad, sicil);
    printf("Deney 4   : Isı Sığası (V = %g m³)\n", *V);
    cizgiCiz();
    for (i = 0; i < MALZEME_SAYISI; i++) {
        isimYazdir(*(isimler + i), ISIM_GENISLIGI);
        printf(" : m = %10.2f kg  ->  C = %12.2f J/K\n",
               (*(ro + i)) * (*V), *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxI, &minI, isimler, "J/K");

    cizgiCiz();
    printf("Yorum: Isı sığası, cismin sıcaklığını 1 K artırmak için gereken ısıdır.\n");
    printf("       C büyükse cismi ısıtmak için daha fazla enerji gerekir.\n");

    free(sonuclar);
}

/* Deney 5: ΔL = L0 * α * ΔT ,  L = L0 + ΔL */
void boycaUzamaDeneyi(const char *ad, const char *sicil, const char **isimler,
                      const double *alfa, const double *L0, const double *dT)
{
    int i, maxI, minI;
    double deltaL_m;
    double *sonuclar = (double *) malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("HATA: Bellek ayrılamadı, deney yapılamıyor!\n");
        return;
    }

    /* diziye ΔL milimetre cinsinden yazılıyor (metre çok küçük kalıyor) */
    for (i = 0; i < MALZEME_SAYISI; i++) {
        deltaL_m = (*L0) * (*(alfa + i)) * (*dT);
        *(sonuclar + i) = deltaL_m * 1000.0;
    }

    tutanakBasligi(ad, sicil);
    printf("Deney 5   : Boyca Uzama (L0 = %g m, ΔT = %.2f °C)\n", *L0, *dT);
    cizgiCiz();
    for (i = 0; i < MALZEME_SAYISI; i++) {
        isimYazdir(*(isimler + i), ISIM_GENISLIGI);
        /* son boy = L0 + ΔL, ΔL'yi tekrar metreye çeviriyoruz */
        printf(" : ΔL = %9.2f mm   L = %.6f m\n", *(sonuclar + i),
               *L0 + *(sonuclar + i) / 1000.0);
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxI, &minI, isimler, "mm");

    cizgiCiz();
    printf("Yorum: ");
    if (*dT > 0)
        printf("Isınan çubuklar uzadı.");
    else if (*dT < 0)
        printf("Soğuyan çubuklar kısaldı (ΔL negatif).");
    else
        printf("Sıcaklık değişmediği için boy değişmedi.");
    printf(" Uzama katsayısı büyük olan\n       malzeme (Kurşun) en çok, küçük olan (Titanyum) en az boy değiştirir.\n");

    free(sonuclar);
}

/* Deney 6: ΔV = V0 * (3α) * ΔT , sonuç cm³ */
void hacimceGenlesmeDeneyi(const char *ad, const char *sicil, const char **isimler,
                           const double *alfa, const double *V0, const double *dT)
{
    int i, maxI, minI;
    double beta;   /* hacimce genleşme katsayısı */
    double *sonuclar = (double *) malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("HATA: Bellek ayrılamadı, deney yapılamıyor!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        beta = 3 * (*(alfa + i));
        /* 1 m³ = 1 000 000 cm³ */
        *(sonuclar + i) = (*V0) * beta * (*dT) * 1000000.0;
    }

    tutanakBasligi(ad, sicil);
    printf("Deney 6   : Hacimce Genleşme (V0 = %g m³, ΔT = %.2f °C)\n", *V0, *dT);
    cizgiCiz();
    for (i = 0; i < MALZEME_SAYISI; i++) {
        isimYazdir(*(isimler + i), ISIM_GENISLIGI);
        printf(" : ΔV = %12.2f cm³\n", *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxI, &minI, isimler, "cm³");

    cizgiCiz();
    printf("Yorum: ");
    if (*dT > 0)
        printf("Isınan cisimlerin hacmi arttı (genleşme).\n");
    else if (*dT < 0)
        printf("Soğuyan cisimlerin hacmi azaldı (büzülme).\n");
    else
        printf("Sıcaklık değişmediği için hacim değişmedi.\n");
    printf("       Katı ve izotrop cisimlerde hacimce genleşme katsayısı yaklaşık 3α alınır.\n");

    free(sonuclar);
}

/* Deney 7: P = k * A * (T1 - T2) / d   (Fourier yasası) */
void isiIletimiDeneyi(const char *ad, const char *sicil, const char **isimler,
                      const double *k, const double *A, const double *d,
                      const double *T1, const double *T2)
{
    int i, maxI, minI;
    double *sonuclar = (double *) malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("HATA: Bellek ayrılamadı, deney yapılamıyor!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuclar + i) = (*(k + i)) * (*A) * ((*T1) - (*T2)) / (*d);

    tutanakBasligi(ad, sicil);
    printf("Deney 7   : Isı İletimi (A = %g m², d = %g m, T1 = %.2f °C, T2 = %.2f °C)\n",
           *A, *d, *T1, *T2);
    cizgiCiz();
    for (i = 0; i < MALZEME_SAYISI; i++) {
        isimYazdir(*(isimler + i), ISIM_GENISLIGI);
        printf(" : P = %14.2f W\n", *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxI, &minI, isimler, "W");

    cizgiCiz();
    printf("Yorum: ");
    if (*T1 > *T2)
        printf("Isı sıcak taraftan (T1) soğuk tarafa (T2) doğru akıyor.\n");
    else if (*T1 < *T2)
        printf("T2 daha sıcak olduğu için ısı ters yönde (T2 -> T1) akıyor, P negatif çıktı.\n");
    else
        printf("İki taraf aynı sıcaklıkta olduğu için ısı akışı olmadı.\n");
    printf("       İletkenliği büyük metaller (Gümüş, Bakır) ısıyı iyi iletir, Cam ise yalıtkandır.\n");

    free(sonuclar);
}

/* Deney 8: t = m * c * ΔT / P , ayrıca dakika:saniye */
void isiticiSuresiDeneyi(const char *ad, const char *sicil, const char **isimler,
                         const double *c, const double *m, const double *dT,
                         const double *P)
{
    int i, maxI, minI;
    int dakika;
    double saniye;
    double *sonuclar = (double *) malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("HATA: Bellek ayrılamadı, deney yapılamıyor!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuclar + i) = (*m) * (*(c + i)) * (*dT) / (*P);

    tutanakBasligi(ad, sicil);
    printf("Deney 8   : Isıtıcı Süresi (m = %.2f kg, ΔT = %.2f °C, P = %.2f W)\n", *m, *dT, *P);
    cizgiCiz();
    for (i = 0; i < MALZEME_SAYISI; i++) {
        dakika = (int) (*(sonuclar + i) / 60);
        saniye = *(sonuclar + i) - dakika * 60;
        isimYazdir(*(isimler + i), ISIM_GENISLIGI);
        printf(" : t = %11.2f s  (%4d dk : %05.2f sn)\n", *(sonuclar + i), dakika, saniye);
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxI, &minI, isimler, "s");

    cizgiCiz();
    printf("Yorum: Isıtıcı kayıpsız kabul edildi, verdiği enerjinin tamamı cisme geçer.\n");
    printf("       Özgül ısısı büyük olan malzemeyi ısıtmak daha uzun sürer.\n");

    free(sonuclar);
}

/* Deney 9: T_son = (m1*c*T1 + m2*c_su*T2) / (m1*c + m2*c_su) */
void isilDengeDeneyi(const char *ad, const char *sicil, const char **isimler,
                     const double *c, const double *m1, const double *T1,
                     const double *m2, const double *T2)
{
    int i, maxI, minI;
    double pay, payda;
    double *sonuclar = (double *) malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("HATA: Bellek ayrılamadı, deney yapılamıyor!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        pay = (*m1) * (*(c + i)) * (*T1) + (*m2) * C_SU * (*T2);
        payda = (*m1) * (*(c + i)) + (*m2) * C_SU;
        *(sonuclar + i) = pay / payda;
    }

    tutanakBasligi(ad, sicil);
    printf("Deney 9   : Isıl Denge (m1 = %.2f kg, T1 = %.2f °C, m2 = %.2f kg su, T2 = %.2f °C)\n",
           *m1, *T1, *m2, *T2);
    cizgiCiz();
    for (i = 0; i < MALZEME_SAYISI; i++) {
        isimYazdir(*(isimler + i), ISIM_GENISLIGI);
        printf(" : T_son = %9.2f °C\n", *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxI, &minI, isimler, "°C");

    cizgiCiz();
    printf("Yorum: ");
    if (*T1 > *T2)
        printf("Malzeme sudan sıcak: malzeme ısı verdi, su ısı aldı.\n");
    else if (*T1 < *T2)
        printf("Malzeme sudan soğuk: su ısı verdi, malzeme ısı aldı.\n");
    else
        printf("Sıcaklıklar eşit: ısı alışverişi olmadı.\n");
    printf("       Suyun özgül ısısı (%.0f J/kg.K) çok büyük olduğu için denge sıcaklığı\n", C_SU);
    printf("       suyun sıcaklığına yakın çıkar.\n");

    free(sonuclar);
}
