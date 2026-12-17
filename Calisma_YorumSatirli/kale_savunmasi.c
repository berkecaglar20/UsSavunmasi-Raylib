// =========================================================================
// KALE SAVUNMASI: GOLGELERE KARSI (Orta Cag Fantezi - C & Raylib)
// Tek Dosya Birlestirilmis Sunum Surumu: kale_savunmasi.c
//
// Ekip Uyeleri:
//   - Muzaffer Efe Topaloglu - 26253076
//   - Ramazan Iscen          - 26253056
//   - Berke Caglar           - 26253901
//
// ICINDEKILER (Ctrl+F ile "BOLUM X" yazarak dogrudan ziplayabilirsiniz):
//   BOLUM 1 : Kutuphaneler (#include)
//   BOLUM 2 : Hizli Ayarlar, Ekip Bilgisi, Dosya Yollari ve Renk Paleti
//   BOLUM 3 : Veri Yapilari (enum / struct) ve Fonksiyon Prototipleri
//   BOLUM 4 : Savunma Kural Fonksiyonlari (Canli degisiklik merkezi)
//   BOLUM 5 : Bubble Sort ve Dosya Islemleri (dalgalar / skorlar)
//   BOLUM 6 : Oyun Mantigi ve Zorunlu Pointer Fonksiyonu (HasarVer)
//   BOLUM 7 : Kaynak Yonetimi (Font & Sprite yukleme/temizleme, YaziCiz)
//   BOLUM 8 : Arayuz ve Ekran Cizimleri (Baslik / Oyun / Oyun Bitti)
//   BOLUM 9 : Ana Program (main - pencere, olcekleme, ana dongu)
//
// Derleme (macOS - Homebrew raylib):
//   clang kale_savunmasi.c -o us_savunmasi -O2 -Wall -Wextra \
//     -I"$(brew --prefix raylib)/include" -L"$(brew --prefix raylib)/lib" \
//     -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -lm
//
// Derleme (Windows - MinGW-w64 GCC + C:\raylib):
//   gcc kale_savunmasi.c -o us_savunmasi.exe -O2 -Wall -Wextra \
//     -I"C:\raylib\include" -L"C:\raylib\lib" -lraylib -lopengl32 -lgdi32 -lwinmm -lm
// =========================================================================

// =========================================================================
// BOLUM 1: KUTUPHANELER
// =========================================================================
#include "raylib.h"  // Grafik, pencere, klavye, carpisma ve zaman fonksiyonlari
#include <stdbool.h> // bool, true, false veri tipleri
#include <stdio.h>   // fopen, fscanf, fprintf, fclose (dosya islemleri)
#include <math.h>    // sinf, sqrtf (animasyonlar ve gudumlu ok yon hesabi)
#include <stddef.h>  // NULL kontrolu

// =========================================================================
// BOLUM 2: HIZLI AYARLAR, EKIP BILGISI, DOSYA YOLLARI VE RENK PALETI
// Savunmada hoca sayi, hiz, hasar, bekleme suresi, boyut veya renk
// degistirmeni isterse sadece bu bolumu duzenlemen yeterlidir!
// =========================================================================

// --- 2.1 Ekip Bilgileri (Sag Ust Kose Filigrani - Zorunlu) ---
#define EKIP_UYE_1 "Muzaffer Efe Topaloğlu - 26253076"
#define EKIP_UYE_2 "Ramazan İşçen - 26253056"
#define EKIP_UYE_3 "Berke Çağlar - 26253901"

// --- 2.2 Font, Gorsel ve Veri Dosya Yollari ---
#define FONT_DOSYASI        "assets/font.ttf"
#define FONT_YUKLEME_BOYUTU 48

#define GORSEL_ASKER  "assets/asker_arbalet.png"
#define GORSEL_GOBLIN "assets/goblin_hancer.png"
#define GORSEL_ORK    "assets/ork_savasci.png"
#define GORSEL_OGRE   "assets/ogre_gurz.png"

#define DALGA_DOSYASI "dalgalar.txt"
#define SKOR_DOSYASI  "savunma_skorlari.txt"

// --- 2.3 Dusman Tipi Siniflandirma Esikleri ---
#define OGRE_CAN_ESIGI   180     // Bu can ve uzeri dusmanlar Gurzlu Ogre sayilir
#define GOBLIN_HIZ_ESIGI 110.0f  // Bu hiz ve uzeri dusmanlar Hancerli Goblin sayilir
#define OGRE_HIZ_ESIGI   70.0f   // Bu hizin altindaki agir dusmanlar Ogre sayilir

// --- 2.4 Oyun Kapasite, Can, Hasar, Hiz ve Cooldown Ayarlari ---
#define MAX_DUSMAN 60                // Ayni anda yonetilebilecek en fazla dusman sayisi
#define MAX_MERMI  60                // Ekranda ayni anda bulunabilecek en fazla mermi sayisi
#define MAX_SKOR   50                // Skor dosyasindan okunacak en fazla kayit sayisi

#define BASLANGIC_US_CANI 100        // Ana Ussun (Kalenin) baslangic cani
#define US_HASARI         20         // Varsayilan temel us hasari (yedek sabit)

#define GOBLIN_US_HASARI  10         // Hizli Goblin (hiz >= 110): dusuk hasar
#define ORK_US_HASARI     20         // Orta Ork (70 <= hiz < 110): orta hasar
#define OGRE_US_HASARI    35         // Yavas Agir Ogre (hiz < 70): yuksek hasar

#define STANDART_MERMI_HIZ   620.0f  // SPACE ile atilan normal ok hizi (px/sn)
#define STANDART_MERMI_HASAR 40      // Normal okun dusmana verdigi hasar
#define ATES_BEKLEME_SURESI  0.22f   // Normal atesler arasi bekleme suresi (sn)

#define RADAR_MERMI_HIZ       780.0f // T tusu ile atilan buyulu gudumlu ok hizi (px/sn)
#define RADAR_MERMI_HASAR     120    // Buyulu gudumlu okun verdigi hasar
#define RADAR_COOLDOWN_SURESI 5.0f   // T (Akilli Radar) bekleme suresi (sn - zorunlu)

#define DUSMAN_VURMA_SKORU 100       // Dusman yok edildiginde kazanilan temel skor
#define DUSMAN_HIZ_CARPANI 1.0f      // Tum dusman hizlarini tek yerden olcekle (or: 1.5f)

// --- 2.5 Pencere ve Harita Olculeri ---
#define EKRAN_GENISLIK       1200
#define EKRAN_YUKSEKLIK      700
#define UST_BAR_YUKSEKLIK    78      // Filigranin sigacagi ust HUD yuksekligi
#define RADAR_PANEL_GENISLIK 320     // Sagdaki Bubble Sort Radar paneli genisligi
#define OYUN_ALANI_GENISLIK  (EKRAN_GENISLIK - RADAR_PANEL_GENISLIK)

#define KORIDOR_SAYISI  5            // Yatay serit sayisi (1..5)
#define US_X            20.0f        // Ana Kale duvarinin soldan baslangic X konumu
#define US_GENISLIK     72.0f        // Kale duvarinin genisligi
#define OYUNCU_X        128.0f       // Arbaletli askerin sabit X konumu

#define DUSMAN_GENISLIK  44.0f       // Carpisma kutusu genisligi
#define DUSMAN_YUKSEKLIK 40.0f       // Carpisma kutusu yuksekligi

// --- 2.6 Orta Cag Fantezi Renk Paleti (Toprak / Tas / Parsomen) ---
#define RENK_MESE_KOYU     (Color){ 40, 27, 19, 255 }
#define RENK_MESE_ORTA     (Color){ 64, 43, 29, 255 }
#define RENK_MESE_ACIK     (Color){ 92, 62, 41, 255 }
#define RENK_PIRINC_ALTIN  (Color){ 198, 160, 82, 255 }
#define RENK_PARSOMEN      (Color){ 232, 217, 184, 255 }
#define RENK_PARSOMEN_KOYU (Color){ 214, 195, 156, 255 }
#define RENK_MUREKKEP      (Color){ 48, 32, 22, 255 }
#define RENK_MUREKKEP_SILIK (Color){ 105, 82, 60, 255 }

// =========================================================================
// BOLUM 3: VERI YAPILARI (ENUM / STRUCT) VE FONKSIYON PROTOTIPLERI
// =========================================================================

// Oyun durumlari (3 zorunlu ekran)
typedef enum {
    DURUM_BASLIK = 0,   // Acilis ve yuksek skor ekrani
    DURUM_OYNANIYOR,    // Aktif savas ve radar ekrani
    DURUM_OYUN_BITTI    // Kazanma veya kaybetme sonuc ekrani
} OyunDurumu;

// Bir dusmanin hem canli durumunu hem dalgalar.txt zamanlama bilgisini tutar
typedef struct {
    int id;              // Benzersiz dusman numarasi (1, 2, 3...)
    float x, y;          // Anlik ekran koordinatlari
    int koridor;         // 1..5 arasi serit numarasi
    int can;             // Kalan can
    int maxCan;          // Baslangic cani (can bari orani icin)
    float hiz;           // Ilerleme hizi (px/sn)
    int tehlikePuani;    // Bubble Sort oncelik puani
    bool aktif;          // Sahnede hayatta mi?
    bool radarHedefiMi;  // Bubble Sort sonucunda 1. siradaki hedef mi?

    // dalgalar.txt dosyasindan okunan alanlar
    int dalgaNo;         // Ait oldugu dalga numarasi (1, 2, 3...)
    float cikisSaniyesi; // Sahneye cikacagi saniye
    bool dogduMu;        // Sahneye cikisi gerceklesti mi?
} Dusman;

// Standart arbalet oku veya T tusu ile atilan buyulu gudumlu ok
typedef struct {
    float x, y;          // Anlik koordinat
    float hiz;           // Hareket hizi (px/sn)
    int hasar;           // Verecegi hasar
    bool aktif;          // Ucus halinde mi?

    int koridor;         // Standart merminin atildigi koridor (1..5)
    bool gudumluMu;      // true ise T tusu ile atilan gudumlu oktur
    int hedefDusmanId;   // Gudumlu okun kilitlendigi dusmanin ID'si
} Mermi;

// savunma_skorlari.txt dosyasindaki tek bir skor kaydi
typedef struct {
    int dalga;           // Ulasilan en yuksek dalga
    int vurulan;         // Yok edilen toplam dusman sayisi
    int skor;            // Toplam skor
} SkorKaydi;

// Tum oyun durumunu tek catida toplayan ana yapi
typedef struct {
    OyunDurumu durum;

    Dusman dusmanlar[MAX_DUSMAN];
    int toplamDusmanSayisi;

    Mermi mermiler[MAX_MERMI];

    SkorKaydi skorlar[MAX_SKOR];
    int skorSayisi;

    Dusman radarListesi[MAX_DUSMAN];
    int radarListeSayisi;
    bool radarSiraliMod;       // TAB: false = Ham Liste, true = Bubble Sort
    bool tehlikeyeGoreSirala;  // K  : true = Tehlike Puani, false = Mesafe (X)

    int oyuncuKoridor;         // Arbaletli askerin koridoru (1..5)
    int usCani;                // Kalenin kalan cani
    int toplamSkor;            // Anlik skor
    int vurulanDusman;         // Yok edilen dusman sayisi
    int ulasilanDalga;         // Sahneye cikan en yuksek dalga numarasi
    float gecenSure;           // Kronometre (sn)
    float atesBekleme;         // Normal ates cooldown sayaci
    float radarBekleme;        // T (Akilli Radar) 5 sn cooldown sayaci

    bool kazandiMi;            // Tum dusmanlar temizlendiyse true
    bool skorKaydedildiMi;     // Skorun tek sefer yazilmasini saglar
    bool dalgaDosyaHatasi;     // dalgalar.txt acilamazsa true

    Font oyunFontu;            // LoadFontEx ile 1 kez yuklenir
    bool ozelFontYuklendi;

    Texture2D texAsker;        // LoadTexture ile 1 kez yuklenir
    Texture2D texGoblin;
    Texture2D texOrk;
    Texture2D texOgre;
    bool gorsellerYuklendi;
} OyunVerisi;

// --- Fonksiyon Prototipleri ---
// Bolum 4: Kural fonksiyonlari
float KoridorMerkezY(int koridor);
bool SiralamaTakasGerekliMi(Dusman a, Dusman b, bool tehlikeyeGore);
int DusmanUsHasariHesapla(const Dusman *d);
int TehlikePuaniHesapla(const Dusman *d);
int DusmanSkoruHesapla(const Dusman *d);
Texture2D DusmanGorseliSec(const OyunVerisi *oyun, const Dusman *d);
const char *DusmanKisaAdi(const Dusman *d);
Color DusmanRengiSec(const Dusman *d);

// Bolum 5: Bubble Sort ve dosya islemleri
void DusmanlariBubbleSortSirala(Dusman liste[], int elemanSayisi, bool tehlikeyeGore);
void SkorlariBubbleSortSirala(SkorKaydi skorlar[], int elemanSayisi);
bool DalgalariOku(const char *dosyaAdi, Dusman dusmanlar[], int *toplamDusman);
int SkorlariOku(const char *dosyaAdi, SkorKaydi skorlar[], int maxSkor);
void SkorlariYaz(const char *dosyaAdi, const SkorKaydi skorlar[], int skorSayisi);
void YeniSkoruKaydet(OyunVerisi *oyun);

// Bolum 6: Oyun mantigi ve zorunlu pointer fonksiyonu
void HasarVer(Dusman *hedef, Mermi *m, int *toplamSkor);
void OyunuSifirla(OyunVerisi *oyun);
void OyunuGuncelle(OyunVerisi *oyun, float dt);

// Bolum 7: Font, gorsel ve yazi yardimcilari
void OyunFontunuYukle(OyunVerisi *oyun);
void OyunFontunuTemizle(OyunVerisi *oyun);
void OyunGorselleriniYukle(OyunVerisi *oyun);
void OyunGorselleriniTemizle(OyunVerisi *oyun);
void YaziCiz(Font font, const char *metin, int x, int y, int boyut, Color renk);

// Bolum 8: Ekran ve filigran cizimleri
void FiligranCiz(Font font);
void BaslikEkraniCiz(const OyunVerisi *oyun);
void OyunEkraniCiz(const OyunVerisi *oyun);
void OyunBittiEkraniCiz(const OyunVerisi *oyun);

// =========================================================================
// BOLUM 4: SAVUNMA KURAL FONKSIYONLARI (CANLI DEGISIKLIK MERKEZI)
// Sunum sirasinda "siralama ters olsun", "puan formulu degissin",
// "su dusman daha cok hasar versin" gibi tum istekler buradan yapilir.
// =========================================================================

// Kural 1: 1..5 arasi koridor numarasini ekrandaki Y merkezine cevirir.
float KoridorMerkezY(int koridor) {
    float alanYuksekligi = (float)(EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK);
    float koridorYuksekligi = alanYuksekligi / (float)KORIDOR_SAYISI;
    return (float)UST_BAR_YUKSEKLIK + ((float)(koridor - 1) + 0.5f) * koridorYuksekligi;
}

// Kural 2: Bubble Sort'ta iki dusmanin yer degistirme kosulu.
// Tersine siralama istenirse sadece '<' / '>' isaretini degistirmek yeterlidir.
bool SiralamaTakasGerekliMi(Dusman a, Dusman b, bool tehlikeyeGore) {
    if (tehlikeyeGore) {
        // Tehlike puanina gore BUYUKTEN KUCUGE (en tehlikeli 1. sirada)
        return (a.tehlikePuani < b.tehlikePuani);
    } else {
        // Usse olan X mesafesine gore KUCUKTEN BUYUGE (en yakin 1. sirada)
        return (a.x > b.x);
    }
}

// Kural 3: Dusmanin hiz/can sinifina gore kaleye verdigi hasar.
int DusmanUsHasariHesapla(const Dusman *d) {
    if (d->hiz >= GOBLIN_HIZ_ESIGI) {
        return GOBLIN_US_HASARI; // Hizli Goblin -> 10 hasar
    } else if (d->hiz < OGRE_HIZ_ESIGI || d->maxCan >= OGRE_CAN_ESIGI) {
        return OGRE_US_HASARI;   // Yavas Agir Ogre -> 35 hasar
    } else {
        return ORK_US_HASARI;    // Orta Hizli Ork -> 20 hasar
    }
}

// Kural 4: Bubble Sort'un kullandigi tehlike puani formulu.
int TehlikePuaniHesapla(const Dusman *d) {
    float mesafe = d->x - (US_X + US_GENISLIK);
    if (mesafe < 0.0f) mesafe = 0.0f;

    int yakinlikPuani = (int)(OYUN_ALANI_GENISLIK - mesafe);
    int canPuani = d->can / 2;
    int hasarPuani = DusmanUsHasariHesapla(d) * 3;

    return yakinlikPuani + canPuani + hasarPuani;
}

// Kural 5: Dusman yok edildiginde kazanilan skor formulu.
int DusmanSkoruHesapla(const Dusman *d) {
    return DUSMAN_VURMA_SKORU + (d->maxCan / 2);
}

// Kural 6: Dusman turune gore sprite, kisa ad ve yedek renk secimi.
Texture2D DusmanGorseliSec(const OyunVerisi *oyun, const Dusman *d) {
    if (d->maxCan >= OGRE_CAN_ESIGI || d->hiz < OGRE_HIZ_ESIGI) {
        return oyun->texOgre;
    } else if (d->hiz >= GOBLIN_HIZ_ESIGI) {
        return oyun->texGoblin;
    } else {
        return oyun->texOrk;
    }
}

const char *DusmanKisaAdi(const Dusman *d) {
    if (d->maxCan >= OGRE_CAN_ESIGI || d->hiz < OGRE_HIZ_ESIGI) {
        return "OGRE";
    } else if (d->hiz >= GOBLIN_HIZ_ESIGI) {
        return "GOBLIN";
    } else {
        return "ORK";
    }
}

Color DusmanRengiSec(const Dusman *d) {
    if (d->maxCan >= OGRE_CAN_ESIGI || d->hiz < OGRE_HIZ_ESIGI) {
        return (Color){ 165, 62, 48, 255 };  // Toprak-kizil Ogre tonu
    } else if (d->hiz >= GOBLIN_HIZ_ESIGI) {
        return (Color){ 95, 165, 72, 255 };  // Orman yesili Goblin tonu
    } else {
        return (Color){ 120, 140, 78, 255 }; // Zeytin yesili Ork tonu
    }
}

// =========================================================================
// BOLUM 5: BUBBLE SORT VE DOSYA ISLEMLERI (dalgalar.txt / savunma_skorlari.txt)
// =========================================================================

// Bubble Sort 1: Aktif dusmanlari SiralamaTakasGerekliMi() kuralina gore siralar.
void DusmanlariBubbleSortSirala(Dusman liste[], int elemanSayisi, bool tehlikeyeGore) {
    for (int i = 0; i < elemanSayisi - 1; i++) {
        for (int j = 0; j < elemanSayisi - 1 - i; j++) {
            if (SiralamaTakasGerekliMi(liste[j], liste[j + 1], tehlikeyeGore)) {
                Dusman gecici = liste[j];
                liste[j] = liste[j + 1];
                liste[j + 1] = gecici;
            }
        }
    }
}

// Bubble Sort 2: Yuksek skor tablosunu buyukten kucuge siralar.
void SkorlariBubbleSortSirala(SkorKaydi skorlar[], int elemanSayisi) {
    for (int i = 0; i < elemanSayisi - 1; i++) {
        for (int j = 0; j < elemanSayisi - 1 - i; j++) {
            if (skorlar[j].skor < skorlar[j + 1].skor) {
                SkorKaydi gecici = skorlar[j];
                skorlar[j] = skorlar[j + 1];
                skorlar[j + 1] = gecici;
            }
        }
    }
}

// Harici dosyadan okuma: dalgalar.txt
// Satir formati: DalgaNo CikisSaniyesi Koridor Can Hiz
bool DalgalariOku(const char *dosyaAdi, Dusman dusmanlar[], int *toplamDusman) {
    FILE *dosya = fopen(dosyaAdi, "r");
    *toplamDusman = 0;

    if (dosya == NULL) {
        return false;
    }

    int dalgaNo, koridor, can;
    float cikisSaniyesi, hiz;

    while (*toplamDusman < MAX_DUSMAN &&
           fscanf(dosya, "%d %f %d %d %f", &dalgaNo, &cikisSaniyesi, &koridor, &can, &hiz) == 5) {

        // Hatali .txt degerlerine karsi guvenli sinirlama
        if (koridor < 1) koridor = 1;
        if (koridor > KORIDOR_SAYISI) koridor = KORIDOR_SAYISI;
        if (can < 10) can = 10;
        if (hiz < 10.0f) hiz = 10.0f;

        int idx = *toplamDusman;
        dusmanlar[idx].id = idx + 1;
        dusmanlar[idx].dalgaNo = dalgaNo;
        dusmanlar[idx].cikisSaniyesi = cikisSaniyesi;
        dusmanlar[idx].koridor = koridor;
        dusmanlar[idx].can = can;
        dusmanlar[idx].maxCan = can;
        dusmanlar[idx].hiz = hiz * DUSMAN_HIZ_CARPANI;

        dusmanlar[idx].x = (float)OYUN_ALANI_GENISLIK - 20.0f;
        dusmanlar[idx].y = KoridorMerkezY(koridor);

        dusmanlar[idx].tehlikePuani = 0;
        dusmanlar[idx].aktif = false;
        dusmanlar[idx].radarHedefiMi = false;
        dusmanlar[idx].dogduMu = false;

        (*toplamDusman)++;
    }

    fclose(dosya);
    return (*toplamDusman > 0);
}

// Kalicilik (okuma): savunma_skorlari.txt -> Dalga Vurulan Skor
int SkorlariOku(const char *dosyaAdi, SkorKaydi skorlar[], int maxSkor) {
    FILE *dosya = fopen(dosyaAdi, "r");
    if (dosya == NULL) {
        return 0; // Dosya henuz yoksa bos liste ile basla
    }

    int sayac = 0;
    while (sayac < maxSkor &&
           fscanf(dosya, "%d %d %d", &skorlar[sayac].dalga,
                  &skorlar[sayac].vurulan, &skorlar[sayac].skor) == 3) {
        sayac++;
    }

    fclose(dosya);
    SkorlariBubbleSortSirala(skorlar, sayac);
    return sayac;
}

// Kalicilik (yazma): sirali skorlari dosyaya yazar.
void SkorlariYaz(const char *dosyaAdi, const SkorKaydi skorlar[], int skorSayisi) {
    FILE *dosya = fopen(dosyaAdi, "w");
    if (dosya == NULL) {
        return;
    }

    for (int i = 0; i < skorSayisi; i++) {
        fprintf(dosya, "%d %d %d\n", skorlar[i].dalga, skorlar[i].vurulan, skorlar[i].skor);
    }

    fclose(dosya);
}

// Oyun bitince skoru bir kez ekler, Bubble Sort ile siralar ve kaydeder.
void YeniSkoruKaydet(OyunVerisi *oyun) {
    if (oyun->skorKaydedildiMi) {
        return;
    }

    SkorKaydi yeni;
    yeni.dalga = oyun->ulasilanDalga;
    yeni.vurulan = oyun->vurulanDusman;
    yeni.skor = oyun->toplamSkor;

    if (oyun->skorSayisi < MAX_SKOR) {
        oyun->skorlar[oyun->skorSayisi] = yeni;
        oyun->skorSayisi++;
    } else if (yeni.skor > oyun->skorlar[MAX_SKOR - 1].skor) {
        oyun->skorlar[MAX_SKOR - 1] = yeni;
    }

    SkorlariBubbleSortSirala(oyun->skorlar, oyun->skorSayisi);
    SkorlariYaz(SKOR_DOSYASI, oyun->skorlar, oyun->skorSayisi);
    oyun->skorKaydedildiMi = true;
}

// =========================================================================
// BOLUM 6: OYUN MANTIGI VE ZORUNLU POINTER FONKSIYONU (HasarVer)
// =========================================================================

// ZORUNLU ISARETCI (POINTER) FONKSIYONU - Foydeki tam imza:
// Mermi carptiginda dusman canini azaltir, mermiyi kapatir, olurse *toplamSkor artirir.
void HasarVer(Dusman *hedef, Mermi *m, int *toplamSkor) {
    if (hedef == NULL || m == NULL || toplamSkor == NULL) {
        return;
    }

    hedef->can -= m->hasar; // Pointer uzerinden can azaltma
    m->aktif = false;       // Mermiyi pasif yapma

    if (hedef->can <= 0) {
        hedef->can = 0;
        hedef->aktif = false;
        hedef->radarHedefiMi = false;
        *toplamSkor += DusmanSkoruHesapla(hedef); // Pointer uzerinden skor artisi
    }
}

// Tum oyun degiskenlerini sifirlar ve dosyalari yeniden yukler.
void OyunuSifirla(OyunVerisi *oyun) {
    oyun->oyuncuKoridor = 3; // Ortadaki 3. koridorda basla
    oyun->usCani = BASLANGIC_US_CANI;
    oyun->toplamSkor = 0;
    oyun->vurulanDusman = 0;
    oyun->ulasilanDalga = 1;
    oyun->gecenSure = 0.0f;
    oyun->atesBekleme = 0.0f;
    oyun->radarBekleme = 0.0f; // Oyun basinda T (Akilli Radar) hazir
    oyun->radarListeSayisi = 0;
    oyun->radarSiraliMod = true;
    oyun->tehlikeyeGoreSirala = true;
    oyun->kazandiMi = false;
    oyun->skorKaydedildiMi = false;

    for (int i = 0; i < MAX_MERMI; i++) {
        oyun->mermiler[i].aktif = false;
        oyun->mermiler[i].gudumluMu = false;
        oyun->mermiler[i].hedefDusmanId = -1;
    }

    bool okundu = DalgalariOku(DALGA_DOSYASI, oyun->dusmanlar, &oyun->toplamDusmanSayisi);
    oyun->dalgaDosyaHatasi = !okundu;

    oyun->skorSayisi = SkorlariOku(SKOR_DOSYASI, oyun->skorlar, MAX_SKOR);
}

// Yardimci: Bos yuva bulup standart arbalet oku atesler (SPACE).
static void StandartAtesEt(OyunVerisi *oyun) {
    for (int i = 0; i < MAX_MERMI; i++) {
        if (!oyun->mermiler[i].aktif) {
            oyun->mermiler[i].aktif = true;
            oyun->mermiler[i].gudumluMu = false;
            oyun->mermiler[i].hedefDusmanId = -1;
            oyun->mermiler[i].koridor = oyun->oyuncuKoridor;
            oyun->mermiler[i].x = OYUNCU_X + 26.0f;
            oyun->mermiler[i].y = KoridorMerkezY(oyun->oyuncuKoridor);
            oyun->mermiler[i].hiz = STANDART_MERMI_HIZ;
            oyun->mermiler[i].hasar = STANDART_MERMI_HASAR;
            oyun->atesBekleme = ATES_BEKLEME_SURESI;
            break;
        }
    }
}

// Yardimci: Bubble Sort 1. siradaki hedefe buyulu gudumlu ok atesler (T).
static void OzelRadarAtesiEt(OyunVerisi *oyun) {
    if (oyun->radarBekleme > 0.0f) {
        return;
    }

    Dusman siraliListe[MAX_DUSMAN];
    int aktifSayisi = 0;
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        if (oyun->dusmanlar[i].aktif) {
            siraliListe[aktifSayisi++] = oyun->dusmanlar[i];
        }
    }

    if (aktifSayisi == 0) {
        return;
    }

    DusmanlariBubbleSortSirala(siraliListe, aktifSayisi, oyun->tehlikeyeGoreSirala);
    int kilitliHedefId = siraliListe[0].id;

    for (int i = 0; i < MAX_MERMI; i++) {
        if (!oyun->mermiler[i].aktif) {
            oyun->mermiler[i].aktif = true;
            oyun->mermiler[i].gudumluMu = true;
            oyun->mermiler[i].hedefDusmanId = kilitliHedefId;
            oyun->mermiler[i].koridor = oyun->oyuncuKoridor;
            oyun->mermiler[i].x = OYUNCU_X + 26.0f;
            oyun->mermiler[i].y = KoridorMerkezY(oyun->oyuncuKoridor);
            oyun->mermiler[i].hiz = RADAR_MERMI_HIZ;
            oyun->mermiler[i].hasar = RADAR_MERMI_HASAR;
            oyun->radarBekleme = RADAR_COOLDOWN_SURESI;
            break;
        }
    }
}

// Yardimci: Radar listesini gunceller; sirali modda 1. hedefi kirmizi isaretler.
static void RadarListesiniGuncelle(OyunVerisi *oyun) {
    oyun->radarListeSayisi = 0;

    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        oyun->dusmanlar[i].radarHedefiMi = false;

        if (oyun->dusmanlar[i].aktif) {
            oyun->dusmanlar[i].tehlikePuani = TehlikePuaniHesapla(&oyun->dusmanlar[i]);
            oyun->radarListesi[oyun->radarListeSayisi++] = oyun->dusmanlar[i];
        }
    }

    if (oyun->radarSiraliMod && oyun->radarListeSayisi > 0) {
        DusmanlariBubbleSortSirala(oyun->radarListesi, oyun->radarListeSayisi, oyun->tehlikeyeGoreSirala);
        int enTehlikeliId = oyun->radarListesi[0].id;

        for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
            if (oyun->dusmanlar[i].aktif && oyun->dusmanlar[i].id == enTehlikeliId) {
                oyun->dusmanlar[i].radarHedefiMi = true;
                break;
            }
        }
    }
}

// Yardimci: ID ile aktif dusman pointer'i dondurur (gudumlu ok takibi icin).
static Dusman *IdIleAktifDusmanBul(OyunVerisi *oyun, int hedefId) {
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        if (oyun->dusmanlar[i].aktif && oyun->dusmanlar[i].id == hedefId) {
            return &oyun->dusmanlar[i];
        }
    }
    return NULL;
}

// Her karede (60 FPS) tum giris, hareket, carpisma, radar ve bitis kosullarini isletir.
void OyunuGuncelle(OyunVerisi *oyun, float dt) {
    // 1. Kronometre ve cooldown sayaclari
    oyun->gecenSure += dt;
    if (oyun->atesBekleme > 0.0f) oyun->atesBekleme -= dt;
    if (oyun->radarBekleme > 0.0f) oyun->radarBekleme -= dt;
    if (oyun->radarBekleme < 0.0f) oyun->radarBekleme = 0.0f;

    // 2. Klavye kontrolleri
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
        if (oyun->oyuncuKoridor > 1) oyun->oyuncuKoridor--;
    }
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
        if (oyun->oyuncuKoridor < KORIDOR_SAYISI) oyun->oyuncuKoridor++;
    }
    if (IsKeyDown(KEY_SPACE) && oyun->atesBekleme <= 0.0f) {
        StandartAtesEt(oyun);
    }
    if (IsKeyPressed(KEY_T)) {
        OzelRadarAtesiEt(oyun);
    }
    if (IsKeyPressed(KEY_TAB)) {
        oyun->radarSiraliMod = !oyun->radarSiraliMod;
    }
    if (IsKeyPressed(KEY_K)) {
        oyun->tehlikeyeGoreSirala = !oyun->tehlikeyeGoreSirala;
    }

    // 3. dalgalar.txt zamanlamasina gore dusman dogurma ve hareket
    int kalanDusmanSayisi = 0;
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        Dusman *d = &oyun->dusmanlar[i];

        if (!d->dogduMu && oyun->gecenSure >= d->cikisSaniyesi) {
            d->dogduMu = true;
            d->aktif = true;
            if (d->dalgaNo > oyun->ulasilanDalga) {
                oyun->ulasilanDalga = d->dalgaNo;
            }
        }

        if (!d->dogduMu || d->aktif) {
            kalanDusmanSayisi++;
        }

        if (d->aktif) {
            d->x -= d->hiz * dt;

            if (d->x <= US_X + US_GENISLIK) {
                oyun->usCani -= DusmanUsHasariHesapla(d);
                if (oyun->usCani < 0) oyun->usCani = 0;
                d->aktif = false;
                d->radarHedefiMi = false;
            }
        }
    }

    // 4. Mermi hareketi ve carpisma kontrolleri
    for (int i = 0; i < MAX_MERMI; i++) {
        Mermi *m = &oyun->mermiler[i];
        if (!m->aktif) continue;

        if (m->gudumluMu) {
            Dusman *hedef = IdIleAktifDusmanBul(oyun, m->hedefDusmanId);
            if (hedef == NULL) {
                m->aktif = false;
                continue;
            }

            float dx = hedef->x - m->x;
            float dy = hedef->y - m->y;
            float mesafe = sqrtf(dx * dx + dy * dy);

            if (mesafe < 24.0f) {
                bool onceAktif = hedef->aktif;
                HasarVer(hedef, m, &oyun->toplamSkor);
                if (onceAktif && !hedef->aktif) {
                    oyun->vurulanDusman++;
                }
            } else {
                m->x += (dx / mesafe) * m->hiz * dt;
                m->y += (dy / mesafe) * m->hiz * dt;
            }
        } else {
            m->x += m->hiz * dt;
            if (m->x > OYUN_ALANI_GENISLIK) {
                m->aktif = false;
                continue;
            }

            Rectangle mermiKutu = { m->x - 8.0f, m->y - 4.0f, 16.0f, 8.0f };
            for (int j = 0; j < oyun->toplamDusmanSayisi; j++) {
                Dusman *d = &oyun->dusmanlar[j];
                if (!d->aktif || d->koridor != m->koridor) continue;

                Rectangle dusmanKutu = {
                    d->x - DUSMAN_GENISLIK / 2.0f,
                    d->y - DUSMAN_YUKSEKLIK / 2.0f,
                    DUSMAN_GENISLIK,
                    DUSMAN_YUKSEKLIK
                };

                if (CheckCollisionRecs(mermiKutu, dusmanKutu)) {
                    bool onceAktif = d->aktif;
                    HasarVer(d, m, &oyun->toplamSkor);
                    if (onceAktif && !d->aktif) {
                        oyun->vurulanDusman++;
                    }
                    break;
                }
            }
        }
    }

    // 5. Radar listesini ve Bubble Sort hedefini guncelle
    RadarListesiniGuncelle(oyun);

    // 6. Oyun bitti kosullari (Kaybetme / Zafer)
    if (oyun->usCani <= 0) {
        oyun->kazandiMi = false;
        oyun->durum = DURUM_OYUN_BITTI;
        YeniSkoruKaydet(oyun);
    } else if (kalanDusmanSayisi == 0 && oyun->toplamDusmanSayisi > 0) {
        oyun->kazandiMi = true;
        oyun->durum = DURUM_OYUN_BITTI;
        YeniSkoruKaydet(oyun);
    }
}

// =========================================================================
// BOLUM 7: KAYNAK YONETIMI (FONT VE SPRITE YUKLEME / TEMIZLEME, YAZI)
// Bellek yonetimi kurali: Load* donguden ONCE 1 kez, Unload* kapanista 1 kez.
// =========================================================================

void OyunFontunuYukle(OyunVerisi *oyun) {
    int kodNoktalari[110];
    int adet = 0;

    for (int c = 32; c <= 126; c++) {
        kodNoktalari[adet++] = c;
    }

    int turkceHarfler[12] = {
        0x00C7, 0x00E7, // Ç, ç
        0x011E, 0x011F, // Ğ, ğ
        0x0130, 0x0131, // İ, ı
        0x00D6, 0x00F6, // Ö, ö
        0x015E, 0x015F, // Ş, ş
        0x00DC, 0x00FC  // Ü, ü
    };
    for (int i = 0; i < 12; i++) {
        kodNoktalari[adet++] = turkceHarfler[i];
    }

    if (FileExists(FONT_DOSYASI)) {
        oyun->oyunFontu = LoadFontEx(FONT_DOSYASI, FONT_YUKLEME_BOYUTU, kodNoktalari, adet);
        SetTextureFilter(oyun->oyunFontu.texture, TEXTURE_FILTER_BILINEAR);
        oyun->ozelFontYuklendi = true;
    } else {
        oyun->oyunFontu = GetFontDefault();
        oyun->ozelFontYuklendi = false;
    }
}

void OyunFontunuTemizle(OyunVerisi *oyun) {
    if (oyun->ozelFontYuklendi) {
        UnloadFont(oyun->oyunFontu);
        oyun->ozelFontYuklendi = false;
    }
}

void OyunGorselleriniYukle(OyunVerisi *oyun) {
    if (FileExists(GORSEL_ASKER) && FileExists(GORSEL_GOBLIN) &&
        FileExists(GORSEL_ORK) && FileExists(GORSEL_OGRE)) {
        oyun->texAsker  = LoadTexture(GORSEL_ASKER);
        oyun->texGoblin = LoadTexture(GORSEL_GOBLIN);
        oyun->texOrk    = LoadTexture(GORSEL_ORK);
        oyun->texOgre   = LoadTexture(GORSEL_OGRE);

        SetTextureFilter(oyun->texAsker, TEXTURE_FILTER_BILINEAR);
        SetTextureFilter(oyun->texGoblin, TEXTURE_FILTER_BILINEAR);
        SetTextureFilter(oyun->texOrk, TEXTURE_FILTER_BILINEAR);
        SetTextureFilter(oyun->texOgre, TEXTURE_FILTER_BILINEAR);

        oyun->gorsellerYuklendi = true;
    } else {
        oyun->gorsellerYuklendi = false;
    }
}

void OyunGorselleriniTemizle(OyunVerisi *oyun) {
    if (oyun->gorsellerYuklendi) {
        UnloadTexture(oyun->texAsker);
        UnloadTexture(oyun->texGoblin);
        UnloadTexture(oyun->texOrk);
        UnloadTexture(oyun->texOgre);
        oyun->gorsellerYuklendi = false;
    }
}

void YaziCiz(Font font, const char *metin, int x, int y, int boyut, Color renk) {
    Vector2 konum = { (float)x, (float)y };
    DrawTextEx(font, metin, konum, (float)boyut, 1.0f, renk);
}

// =========================================================================
// BOLUM 8: ARAYUZ VE EKRAN CIZIMLERI (PARSOMEN / MESE / KALE / CAYIR)
// =========================================================================

// Yardimci: Mese & pirinc cerceveli ahsap panel
static void AhsapPanelCiz(int x, int y, int g, int yuks, Color icRenk) {
    DrawRectangle(x + 3, y + 3, g, yuks, (Color){ 15, 10, 8, 120 });
    DrawRectangle(x, y, g, yuks, icRenk);
    DrawRectangleLinesEx((Rectangle){ (float)x, (float)y, (float)g, (float)yuks }, 3.0f, RENK_MESE_ACIK);
    DrawRectangleLinesEx((Rectangle){ (float)x + 3, (float)y + 3, (float)g - 6, (float)yuks - 6 }, 1.5f, RENK_PIRINC_ALTIN);

    DrawCircle(x + 9, y + 9, 2.5f, RENK_PIRINC_ALTIN);
    DrawCircle(x + g - 9, y + 9, 2.5f, RENK_PIRINC_ALTIN);
    DrawCircle(x + 9, y + yuks - 9, 2.5f, RENK_PIRINC_ALTIN);
    DrawCircle(x + g - 9, y + yuks - 9, 2.5f, RENK_PIRINC_ALTIN);
}

// Zorunlu filigran: Sag ust kosede surekli gorunur ekip tabelasi
void FiligranCiz(Font font) {
    int kutuG = 286;
    int kutuYuks = 62;
    int kutuX = EKRAN_GENISLIK - kutuG - 10;
    int kutuY = 8;

    DrawRectangle(kutuX, kutuY, kutuG, kutuYuks, (Color){ 28, 19, 13, 240 });
    DrawRectangleLinesEx((Rectangle){ (float)kutuX, (float)kutuY, (float)kutuG, (float)kutuYuks }, 2.0f, RENK_PIRINC_ALTIN);

    YaziCiz(font, EKIP_UYE_1, kutuX + 10, kutuY + 5, 15, RENK_PARSOMEN);
    YaziCiz(font, EKIP_UYE_2, kutuX + 10, kutuY + 23, 15, RENK_PARSOMEN);
    YaziCiz(font, EKIP_UYE_3, kutuX + 10, kutuY + 41, 15, RENK_PARSOMEN);
}

// Yardimci: Deterministik cayir cimen ve 5 koridor patikasi (rand() kullanilmaz)
static void CayirArkaPlanCiz(Font font, int aktifKoridor, float koridorYuksekligi, bool baslikModu) {
    for (int k = 1; k <= KORIDOR_SAYISI; k++) {
        float ustY = (float)UST_BAR_YUKSEKLIK + (float)(k - 1) * koridorYuksekligi;
        float ortaY = ustY + koridorYuksekligi * 0.5f;

        Color cimenRenk = (k % 2 == 0) ? (Color){ 72, 114, 52, 255 } : (Color){ 64, 104, 46, 255 };
        if (!baslikModu && k == aktifKoridor) {
            cimenRenk = (Color){ 88, 136, 62, 255 };
        }
        DrawRectangle(0, (int)ustY, OYUN_ALANI_GENISLIK, (int)koridorYuksekligi + 1, cimenRenk);

        DrawRectangle((int)(US_X + US_GENISLIK), (int)(ortaY - 17),
                      OYUN_ALANI_GENISLIK - (int)(US_X + US_GENISLIK), 34,
                      (Color){ 104, 92, 62, 95 });
        DrawRectangle((int)(US_X + US_GENISLIK), (int)(ortaY - 8),
                      OYUN_ALANI_GENISLIK - (int)(US_X + US_GENISLIK), 16,
                      (Color){ 116, 102, 70, 75 });

        DrawLine(0, (int)ustY, OYUN_ALANI_GENISLIK, (int)ustY, (Color){ 48, 82, 35, 255 });

        for (int n = 0; n < 12; n++) {
            int gx = 135 + ((n * 67 + k * 41) % (OYUN_ALANI_GENISLIK - 165));
            int gyOffset = ((n * 29 + k * 17) % 2 == 0) ? -36 : 30;
            int gy = (int)ortaY + gyOffset;

            Color otRenk = (n % 2 == 0) ? (Color){ 48, 84, 34, 255 } : (Color){ 102, 152, 68, 255 };
            DrawLine(gx, gy + 6, gx - 4, gy, otRenk);
            DrawLine(gx, gy + 6, gx, gy - 2, otRenk);
            DrawLine(gx, gy + 6, gx + 4, gy + 1, otRenk);

            if ((n + k) % 3 == 0) {
                Color cicekRenk = ((n + k) % 2 == 0) ? (Color){ 242, 235, 200, 255 } : (Color){ 235, 196, 68, 255 };
                DrawCircle(gx + 14, gy - 4, 2.5f, cicekRenk);
                DrawCircle(gx + 14, gy - 4, 1.0f, (Color){ 170, 110, 40, 255 });
            }

            if ((n + k) % 4 == 1) {
                DrawCircle(gx + 22, (int)ortaY + ((n % 3) - 1) * 7, 2.2f, (Color){ 135, 128, 114, 180 });
            }
        }

        if (!baslikModu) {
            YaziCiz(font, TextFormat("K%d", k), OYUN_ALANI_GENISLIK - 36, (int)(ustY + 8), 16, (Color){ 215, 228, 185, 145 });
        }
    }
}

// Yardimci: Orta Cag tas kale duvari (can dustukce catlaklar olusur)
static void KaleDuvariCiz(int usCani, float gecenSure) {
    int kx = (int)US_X;
    int ky = UST_BAR_YUKSEKLIK + 6;
    int kg = (int)US_GENISLIK;
    int kyuks = EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK - 12;

    DrawRectangle(kx + 4, ky + 4, kg + 6, kyuks, (Color){ 22, 34, 16, 130 });
    DrawRectangle(kx, ky, kg, kyuks, (Color){ 108, 104, 98, 255 });

    int siraYuk = 24;
    for (int y = ky; y < ky + kyuks; y += siraYuk) {
        int siraNo = (y - ky) / siraYuk;
        int yuk = (y + siraYuk > ky + kyuks) ? (ky + kyuks - y) : siraYuk;

        for (int b = 0; b < 2; b++) {
            int bx = kx + b * (kg / 2) + ((siraNo % 2 == 0) ? 0 : 8);
            int bw = (kg / 2) - 2;
            if (bx + bw > kx + kg) bw = kx + kg - bx;
            Color tasRenk = ((siraNo + b) % 3 == 0) ? (Color){ 122, 118, 110, 255 } :
                            ((siraNo + b) % 3 == 1) ? (Color){ 98, 95, 89, 255 } :
                                                      (Color){ 112, 107, 100, 255 };
            DrawRectangle(bx + 1, y + 1, bw, yuk - 2, tasRenk);
        }
        DrawLine(kx, y, kx + kg, y, (Color){ 68, 64, 58, 255 });
    }

    for (int my = ky + 8; my < ky + kyuks - 24; my += 36) {
        DrawRectangle(kx + kg - 4, my, 12, 22, (Color){ 128, 124, 116, 255 });
        DrawRectangleLines(kx + kg - 4, my, 12, 22, (Color){ 62, 58, 52, 255 });
    }

    int kapiY = (int)KoridorMerkezY(3) - 34;
    DrawRectangle(kx + kg - 26, kapiY, 26, 68, (Color){ 78, 50, 30, 255 });
    DrawRectangleLines(kx + kg - 26, kapiY, 26, 68, (Color){ 38, 24, 14, 255 });
    DrawLine(kx + kg - 26, kapiY + 20, kx + kg, kapiY + 20, (Color){ 58, 58, 64, 255 });
    DrawLine(kx + kg - 26, kapiY + 48, kx + kg, kapiY + 48, (Color){ 58, 58, 64, 255 });

    int mesaleYler[2] = { ky + 88, ky + kyuks - 92 };
    for (int i = 0; i < 2; i++) {
        int mx = kx + kg - 12;
        int my = mesaleYler[i];
        float titresim = sinf(gecenSure * 11.0f + (float)i * 2.0f) * 2.0f;

        DrawCircle(mx + 2, my, 16.0f + titresim, (Color){ 255, 160, 45, 45 });
        DrawRectangle(mx - 2, my + 2, 4, 10, RENK_MESE_KOYU);
        DrawCircle(mx, my - 1, 5.5f + titresim * 0.3f, ORANGE);
        DrawCircle(mx, my - 2, 3.0f, YELLOW);
    }

    DrawRectangleLinesEx((Rectangle){ (float)kx, (float)ky, (float)kg, (float)kyuks }, 2.5f, (Color){ 55, 52, 48, 255 });

    if (usCani <= 70) {
        DrawLine(kx + 22, ky + 120, kx + 48, ky + 148, (Color){ 42, 38, 34, 230 });
        DrawLine(kx + 48, ky + 148, kx + 36, ky + 175, (Color){ 42, 38, 34, 230 });
    }
    if (usCani <= 40) {
        DrawLine(kx + 18, ky + 340, kx + 54, ky + 366, (Color){ 36, 30, 28, 240 });
        DrawLine(kx + 54, ky + 366, kx + 40, ky + 398, (Color){ 36, 30, 28, 240 });
        DrawRectangle(kx + kg - 8, ky + 240, 8, 18, (Color){ 45, 38, 34, 200 });
    }
}

// Yardimci: Arbalet oku ve buyulu gudumlu ok cizimi
static void ArbaletOkuCiz(const Mermi *m) {
    if (m->gudumluMu) {
        DrawCircle((int)(m->x - 6), (int)m->y, 11.0f, (Color){ 235, 95, 25, 90 });
        DrawLineEx((Vector2){ m->x - 16, m->y }, (Vector2){ m->x + 12, m->y }, 4.0f, GOLD);
        DrawCircle((int)(m->x + 10), (int)m->y, 5.0f, ORANGE);
        DrawCircle((int)(m->x + 11), (int)m->y, 2.5f, YELLOW);
    } else {
        DrawLineEx((Vector2){ m->x - 12, m->y }, (Vector2){ m->x + 9, m->y }, 3.0f, (Color){ 120, 74, 38, 255 });
        DrawLineEx((Vector2){ m->x - 14, m->y - 4 }, (Vector2){ m->x - 8, m->y }, 2.0f, RAYWHITE);
        DrawLineEx((Vector2){ m->x - 14, m->y + 4 }, (Vector2){ m->x - 8, m->y }, 2.0f, RAYWHITE);
        DrawTriangle((Vector2){ m->x + 16, m->y },
                     (Vector2){ m->x + 7, m->y - 4 },
                     (Vector2){ m->x + 7, m->y + 4 },
                     (Color){ 210, 218, 226, 255 });
    }
}

// Yardimci: Kalici yuksek skor tablosu (Parsomen Kale Seref Defteri)
static void YuksekSkorTablosuCiz(const OyunVerisi *oyun, int x, int y, int genislik) {
    Font f = oyun->oyunFontu;

    AhsapPanelCiz(x, y, genislik, 225, RENK_PARSOMEN);

    YaziCiz(f, "KALE ŞEREF DEFTERİ (Bubble Sort - Kalıcı)", x + 22, y + 14, 19, RENK_MUREKKEP);
    DrawLine(x + 16, y + 42, x + genislik - 16, y + 42, RENK_MUREKKEP_SILIK);

    YaziCiz(f, "SIRA", x + 24, y + 50, 16, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "DALGA", x + 105, y + 50, 16, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "VURULAN", x + 200, y + 50, 16, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "SKOR", x + 335, y + 50, 16, RENK_MUREKKEP_SILIK);

    if (oyun->skorSayisi == 0) {
        YaziCiz(f, "Henüz kayıtlı zafer yok.", x + 125, y + 120, 20, RENK_MUREKKEP_SILIK);
        return;
    }

    int gosterilecek = oyun->skorSayisi < 5 ? oyun->skorSayisi : 5;
    for (int i = 0; i < gosterilecek; i++) {
        int satirY = y + 80 + i * 26;
        Color satirRenk = (i == 0) ? (Color){ 152, 42, 24, 255 } : RENK_MUREKKEP;

        if (i == 0) {
            DrawRectangle(x + 14, satirY - 3, genislik - 28, 24, (Color){ 214, 186, 120, 150 });
        }

        YaziCiz(f, TextFormat("#%d", i + 1), x + 28, satirY, 18, satirRenk);
        YaziCiz(f, TextFormat("%d", oyun->skorlar[i].dalga), x + 122, satirY, 18, satirRenk);
        YaziCiz(f, TextFormat("%d", oyun->skorlar[i].vurulan), x + 228, satirY, 18, satirRenk);
        YaziCiz(f, TextFormat("%d", oyun->skorlar[i].skor), x + 335, satirY, 18, satirRenk);
    }
}

// DURUM 1: Baslik (acilis) ekrani
void BaslikEkraniCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;

    float alanYuk = (float)(EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK);
    float korYuk = alanYuk / (float)KORIDOR_SAYISI;
    DrawRectangle(0, 0, EKRAN_GENISLIK, UST_BAR_YUKSEKLIK, RENK_MESE_KOYU);
    CayirArkaPlanCiz(f, 3, korYuk, true);
    DrawRectangle(OYUN_ALANI_GENISLIK, UST_BAR_YUKSEKLIK, RADAR_PANEL_GENISLIK, (int)alanYuk, (Color){ 58, 94, 42, 255 });
    KaleDuvariCiz(BASLANGIC_US_CANI, 0.0f);
    DrawRectangle(0, 0, EKRAN_GENISLIK, EKRAN_YUKSEKLIK, (Color){ 18, 14, 10, 145 });

    YaziCiz(f, "KALE SAVUNMASI: GÖLGELERE KARŞI", 105, 30, 40, RENK_PIRINC_ALTIN);
    YaziCiz(f, "Orta Çağ Fantezi Strateji & Aksiyon (C & Raylib)", 105, 78, 21, RENK_PARSOMEN);

    // Sol panel: Savas rehberi ve birlikler
    AhsapPanelCiz(105, 130, 485, 380, RENK_PARSOMEN);
    YaziCiz(f, "SAVUNMA REHBERİ", 252, 144, 22, RENK_MUREKKEP);
    DrawLine(125, 174, 570, 174, RENK_MUREKKEP_SILIK);

    YaziCiz(f, "W / S veya Yukarı / Aşağı : Burç Şeridi Değiştir", 125, 184, 17, RENK_MUREKKEP);
    YaziCiz(f, "SPACE : Arbalet Oku Ateşle", 125, 209, 17, RENK_MUREKKEP);
    YaziCiz(f, "T : Büyülü Güdümlü Ok (5 sn Cooldown)", 125, 234, 17, (Color){ 158, 52, 22, 255 });
    YaziCiz(f, "TAB : Ham (Sırasız) / Bubble Sort (Sıralı)", 125, 259, 17, (Color){ 32, 102, 52, 255 });
    YaziCiz(f, "K : Sıralama Kriteri (Tehlike / Mesafe)", 125, 284, 17, RENK_MUREKKEP);
    YaziCiz(f, "F / F11 : Tam Ekran Aç / Kapat", 125, 309, 17, (Color){ 88, 56, 28, 255 });

    DrawRectangle(122, 336, 451, 155, RENK_PARSOMEN_KOYU);
    DrawRectangleLines(122, 336, 451, 155, RENK_MESE_ACIK);
    YaziCiz(f, "BİRLİKLER", 295, 342, 17, RENK_MUREKKEP);

    if (oyun->gorsellerYuklendi) {
        Texture2D ikonlar[4] = { oyun->texAsker, oyun->texGoblin, oyun->texOrk, oyun->texOgre };
        const char *adlar[4] = { "Arbaletçi", "Goblin (10 Hsr)", "Ork (20 Hsr)", "Ogre (35 Hsr)" };
        for (int i = 0; i < 4; i++) {
            int ix = 134 + i * 111;
            Rectangle src = { 0, 0, (float)ikonlar[i].width, (float)ikonlar[i].height };
            Rectangle dst = { (float)ix + 12, 366, 72, 72 };
            DrawTexturePro(ikonlar[i], src, dst, (Vector2){ 0, 0 }, 0.0f, WHITE);
            YaziCiz(f, adlar[i], ix + 1, 444, 14, RENK_MUREKKEP);
        }
    }

    // Sag panel: Yuksek skor defteri
    YuksekSkorTablosuCiz(oyun, 620, 130, 470);

    // Baslatma veya dosya hata uyarisi
    if (oyun->dalgaDosyaHatasi) {
        AhsapPanelCiz(210, 545, 780, 58, (Color){ 115, 28, 24, 245 });
        YaziCiz(f, "HATA: dalgalar.txt bulunamadı! Exe ile aynı klasöre koyun.", 245, 562, 22, WHITE);
    } else {
        AhsapPanelCiz(330, 545, 540, 62, RENK_MESE_ORTA);
        YaziCiz(f, "SAVUNMAYA BAŞLA  [ENTER]", 405, 562, 28, RENK_PIRINC_ALTIN);
    }

    FiligranCiz(f);
}

// Yardimci: Sagdaki parsomen Akilli Radar / Bubble Sort paneli
static void RadarPaneliCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;
    int px = OYUN_ALANI_GENISLIK;
    int py = UST_BAR_YUKSEKLIK;
    int pw = RADAR_PANEL_GENISLIK;
    int ph = EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK;

    DrawRectangle(px, py, pw, ph, RENK_MESE_KOYU);
    DrawRectangle(px + 8, py + 8, pw - 16, ph - 16, RENK_PARSOMEN);
    DrawRectangleLinesEx((Rectangle){ (float)px + 8, (float)py + 8, (float)pw - 16, (float)ph - 16 }, 2.0f, RENK_MESE_ACIK);
    DrawLine(px, py, px, EKRAN_YUKSEKLIK, RENK_PIRINC_ALTIN);

    YaziCiz(f, "GÖZCÜ PARŞÖMENİ", px + 56, py + 16, 21, RENK_MUREKKEP);

    Color modRenk = oyun->radarSiraliMod ? (Color){ 42, 108, 52, 255 } : (Color){ 156, 86, 28, 255 };
    DrawRectangle(px + 16, py + 46, pw - 32, 30, modRenk);
    DrawRectangleLines(px + 16, py + 46, pw - 32, 30, RENK_MESE_KOYU);
    YaziCiz(f, oyun->radarSiraliMod ? "MOD: BUBBLE SORT (SIRALI)" : "MOD: HAM LİSTE (SIRASIZ)",
            px + 34, py + 52, 17, WHITE);

    YaziCiz(f, oyun->tehlikeyeGoreSirala ? "Kriter [K]: Tehlike Puanı (Azalan)" : "Kriter [K]: Kaleye Mesafe (Artan)",
            px + 18, py + 84, 15, RENK_MUREKKEP);
    YaziCiz(f, "[TAB]: Sırasız / Sıralı Geçiş", px + 18, py + 104, 15, (Color){ 135, 62, 22, 255 });

    int tabloY = py + 132;
    DrawLine(px + 16, tabloY - 5, px + pw - 16, tabloY - 5, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "ID", px + 18, tabloY, 15, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "TÜR", px + 54, tabloY, 15, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "KOR", px + 114, tabloY, 15, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "X", px + 158, tabloY, 15, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "CAN", px + 202, tabloY, 15, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "PUAN", px + 252, tabloY, 15, RENK_MUREKKEP_SILIK);
    DrawLine(px + 16, tabloY + 21, px + pw - 16, tabloY + 21, RENK_MUREKKEP_SILIK);

    int satirSayisi = oyun->radarListeSayisi < 13 ? oyun->radarListeSayisi : 13;
    for (int i = 0; i < satirSayisi; i++) {
        const Dusman *d = &oyun->radarListesi[i];
        int sy = tabloY + 28 + i * 28;

        if (oyun->radarSiraliMod && i == 0) {
            DrawRectangle(px + 14, sy - 3, pw - 28, 24, (Color){ 152, 34, 28, 235 });
        } else if (i % 2 == 1) {
            DrawRectangle(px + 14, sy - 3, pw - 28, 24, RENK_PARSOMEN_KOYU);
        }

        Color yaziRenk = (oyun->radarSiraliMod && i == 0) ? (Color){ 255, 238, 175, 255 } : RENK_MUREKKEP;
        YaziCiz(f, TextFormat("#%d", d->id), px + 18, sy, 15, yaziRenk);
        YaziCiz(f, DusmanKisaAdi(d), px + 54, sy, 14, yaziRenk);
        YaziCiz(f, TextFormat("K%d", d->koridor), px + 118, sy, 15, yaziRenk);
        YaziCiz(f, TextFormat("%d", (int)d->x), px + 158, sy, 15, yaziRenk);
        YaziCiz(f, TextFormat("%d", d->can), px + 204, sy, 15, yaziRenk);
        YaziCiz(f, TextFormat("%d", d->tehlikePuani), px + 254, sy, 15, yaziRenk);
    }

    if (oyun->radarListeSayisi == 0) {
        YaziCiz(f, "Ufuk temiz - Düşman bekleniyor", px + 36, tabloY + 50, 17, RENK_MUREKKEP_SILIK);
    }

    int cdY = EKRAN_YUKSEKLIK - 68;
    DrawLine(px + 16, cdY - 12, px + pw - 16, cdY - 12, RENK_MUREKKEP_SILIK);
    if (oyun->radarBekleme <= 0.0f) {
        DrawRectangle(px + 18, cdY, pw - 36, 42, (Color){ 42, 112, 52, 255 });
        DrawRectangleLinesEx((Rectangle){ (float)px + 18, (float)cdY, (float)pw - 36, 42 }, 2.0f, RENK_PIRINC_ALTIN);
        YaziCiz(f, "[T] BÜYÜLÜ OK HAZIR!", px + 56, cdY + 10, 19, WHITE);
    } else {
        float doluluk = 1.0f - (oyun->radarBekleme / RADAR_COOLDOWN_SURESI);
        DrawRectangle(px + 18, cdY, pw - 36, 42, RENK_MESE_KOYU);
        DrawRectangle(px + 18, cdY, (int)((pw - 36) * doluluk), 42, (Color){ 176, 94, 28, 255 });
        DrawRectangleLinesEx((Rectangle){ (float)px + 18, (float)cdY, (float)pw - 36, 42 }, 2.0f, RENK_PIRINC_ALTIN);
        YaziCiz(f, TextFormat("[T] HAZIRLANIYOR: %.1f sn", oyun->radarBekleme), px + 44, cdY + 10, 18, RENK_PARSOMEN);
    }
}

// DURUM 2: Aktif oyun ekrani
void OyunEkraniCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;
    ClearBackground(RENK_MESE_KOYU);

    // 1. Ust bilgi cubugu (HUD)
    DrawRectangle(0, 0, EKRAN_GENISLIK, UST_BAR_YUKSEKLIK, RENK_MESE_KOYU);
    DrawRectangle(0, UST_BAR_YUKSEKLIK - 3, EKRAN_GENISLIK, 3, RENK_PIRINC_ALTIN);

    YaziCiz(f, TextFormat("DALGA: %d", oyun->ulasilanDalga), 18, 26, 23, RENK_PIRINC_ALTIN);
    YaziCiz(f, TextFormat("SÜRE: %.1f sn", oyun->gecenSure), 150, 27, 21, RENK_PARSOMEN);
    YaziCiz(f, TextFormat("SKOR: %d", oyun->toplamSkor), 315, 26, 23, GOLD);
    YaziCiz(f, TextFormat("VURULAN: %d/%d", oyun->vurulanDusman, oyun->toplamDusmanSayisi), 460, 28, 19, (Color){ 158, 218, 118, 255 });

    YaziCiz(f, "KALE:", 625, 27, 20, RENK_PARSOMEN);
    int barX = 690, barY = 25, barG = 192, barYuks = 26;
    float canOrani = (float)oyun->usCani / (float)BASLANGIC_US_CANI;
    DrawRectangle(barX, barY, barG, barYuks, (Color){ 52, 22, 18, 255 });
    DrawRectangle(barX, barY, (int)(barG * canOrani), barYuks,
                  (canOrani > 0.35f) ? (Color){ 72, 158, 62, 255 } : (Color){ 185, 45, 38, 255 });
    DrawRectangleLinesEx((Rectangle){ (float)barX, (float)barY, (float)barG, (float)barYuks }, 2.0f, RENK_PIRINC_ALTIN);
    YaziCiz(f, TextFormat("%d%%", oyun->usCani), barX + 76, barY + 3, 19, WHITE);

    // 2. Cayir arka plan ve 5 koridor
    float alanYuksekligi = (float)(EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK);
    float koridorYuksekligi = alanYuksekligi / (float)KORIDOR_SAYISI;
    CayirArkaPlanCiz(f, oyun->oyuncuKoridor, koridorYuksekligi, false);

    // 3. Ana kale duvari
    KaleDuvariCiz(oyun->usCani, oyun->gecenSure);

    // 4. Arbaletli asker (oyuncu)
    float oy = KoridorMerkezY(oyun->oyuncuKoridor);
    DrawEllipse((int)OYUNCU_X, (int)(oy + 30), 26.0f, 9.0f, (Color){ 20, 32, 14, 115 });
    if (oyun->gorsellerYuklendi) {
        Rectangle src = { 0, 0, (float)oyun->texAsker.width, (float)oyun->texAsker.height };
        Rectangle dst = { OYUNCU_X - 38.0f, oy - 42.0f, 78.0f, 78.0f };
        DrawTexturePro(oyun->texAsker, src, dst, (Vector2){ 0, 0 }, 0.0f, WHITE);
    } else {
        DrawRectangle((int)(OYUNCU_X - 22), (int)(oy - 20), 42, 40, (Color){ 55, 105, 165, 255 });
    }

    // 5. Aktif dusmanlar ve Bubble Sort hedef cercevesi
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        const Dusman *d = &oyun->dusmanlar[i];
        if (!d->aktif) continue;

        float boyut = 82.0f;
        if (d->maxCan >= OGRE_CAN_ESIGI || d->hiz < OGRE_HIZ_ESIGI) boyut = 98.0f;
        else if (d->hiz >= GOBLIN_HIZ_ESIGI) boyut = 76.0f;

        float adimSalinim = sinf(oyun->gecenSure * (d->hiz * 0.12f) + (float)d->id) * 2.5f;
        float spriteX = d->x - boyut * 0.5f;
        float spriteY = d->y - boyut * 0.56f + adimSalinim;

        DrawEllipse((int)d->x, (int)(d->y + boyut * 0.34f), boyut * 0.34f, 8.0f, (Color){ 18, 28, 12, 120 });

        if (oyun->gorsellerYuklendi) {
            Texture2D tex = DusmanGorseliSec(oyun, d);
            Rectangle src = { 0, 0, (float)tex.width, (float)tex.height };
            Rectangle dst = { spriteX, spriteY, boyut, boyut };
            DrawTexturePro(tex, src, dst, (Vector2){ 0, 0 }, 0.0f, WHITE);
        } else {
            DrawRectangle((int)(d->x - 22), (int)(d->y - 20), 44, 40, DusmanRengiSec(d));
        }

        float barG2 = (d->maxCan >= OGRE_CAN_ESIGI) ? 58.0f : 44.0f;
        float barX2 = d->x - barG2 * 0.5f;
        float barY2 = spriteY - 8.0f;
        float dCanOrani = (float)d->can / (float)d->maxCan;

        DrawRectangle((int)barX2, (int)barY2, (int)barG2, 7, (Color){ 32, 22, 16, 230 });
        DrawRectangle((int)barX2 + 1, (int)barY2 + 1, (int)((barG2 - 2) * dCanOrani), 5,
                      (dCanOrani > 0.4f) ? (Color){ 95, 198, 68, 255 } : (Color){ 215, 58, 42, 255 });
        DrawRectangleLines((int)barX2, (int)barY2, (int)barG2, 7, RENK_MESE_ACIK);
        YaziCiz(f, TextFormat("#%d", d->id), (int)(barX2 - 24), (int)(barY2 - 4), 13, RENK_PARSOMEN);

        if (d->radarHedefiMi) {
            float nefes = 3.0f + 2.5f * sinf(oyun->gecenSure * 10.0f);
            Rectangle hedefCerceve = {
                spriteX - nefes + 6.0f,
                spriteY - nefes + 6.0f,
                boyut + nefes * 2.0f - 12.0f,
                boyut + nefes * 2.0f - 10.0f
            };
            DrawRectangleLinesEx(hedefCerceve, 3.0f, (Color){ 225, 42, 34, 255 });
            DrawRectangle((int)(d->x - 36), (int)(hedefCerceve.y + hedefCerceve.height + 2), 72, 18, (Color){ 145, 28, 22, 225 });
            YaziCiz(f, "HEDEF [T]", (int)(d->x - 32), (int)(hedefCerceve.y + hedefCerceve.height + 3), 14, (Color){ 255, 232, 165, 255 });
        }
    }

    // 6. Mermiler
    for (int i = 0; i < MAX_MERMI; i++) {
        const Mermi *m = &oyun->mermiler[i];
        if (!m->aktif) continue;
        ArbaletOkuCiz(m);
    }

    // 7. Radar paneli ve zorunlu filigran
    RadarPaneliCiz(oyun);
    FiligranCiz(f);
}

// DURUM 3: Oyun bitti (zafer / yenilgi) ekrani
void OyunBittiEkraniCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;

    float alanYuk = (float)(EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK);
    float korYuk = alanYuk / (float)KORIDOR_SAYISI;
    DrawRectangle(0, 0, EKRAN_GENISLIK, UST_BAR_YUKSEKLIK, RENK_MESE_KOYU);
    CayirArkaPlanCiz(f, 3, korYuk, true);
    DrawRectangle(OYUN_ALANI_GENISLIK, UST_BAR_YUKSEKLIK, RADAR_PANEL_GENISLIK, (int)alanYuk, (Color){ 58, 94, 42, 255 });
    KaleDuvariCiz(oyun->usCani, 0.0f);
    DrawRectangle(0, 0, EKRAN_GENISLIK, EKRAN_YUKSEKLIK, (Color){ 16, 12, 9, 175 });

    if (oyun->kazandiMi) {
        YaziCiz(f, "ZAFER! KALE BAŞARIYLA SAVUNULDU!", 120, 52, 36, (Color){ 168, 224, 98, 255 });
    } else {
        YaziCiz(f, "KALE DÜŞTÜ - SAVUNMA YARILDI!", 120, 52, 38, (Color){ 235, 86, 72, 255 });
    }

    AhsapPanelCiz(120, 145, 445, 255, RENK_PARSOMEN);
    YaziCiz(f, "SAVAŞ RAPORU", 258, 165, 24, RENK_MUREKKEP);
    DrawLine(142, 198, 542, 198, RENK_MUREKKEP_SILIK);

    YaziCiz(f, TextFormat("Ulaşılan Dalga : %d", oyun->ulasilanDalga), 155, 218, 23, RENK_MUREKKEP);
    YaziCiz(f, TextFormat("Vurulan Düşman : %d / %d", oyun->vurulanDusman, oyun->toplamDusmanSayisi), 155, 258, 23, RENK_MUREKKEP);
    YaziCiz(f, TextFormat("Toplam Skor : %d", oyun->toplamSkor), 155, 298, 25, (Color){ 142, 42, 24, 255 });
    YaziCiz(f, "Skor savunma_skorlari.txt dosyasına kaydedildi.", 145, 358, 16, RENK_MUREKKEP_SILIK);

    YuksekSkorTablosuCiz(oyun, 600, 145, 470);

    AhsapPanelCiz(250, 470, 700, 60, RENK_MESE_ORTA);
    YaziCiz(f, "[ENTER] Tekrar Savun   |   [M] Ana Menü   |   [ESC] Çıkış", 292, 487, 23, RENK_PIRINC_ALTIN);

    FiligranCiz(f);
}

// =========================================================================
// BOLUM 9: ANA PROGRAM (main)
// =========================================================================
int main(void) {
    // 1. Pencere ayarlari (yeniden boyutlandirilabilir & tam ekran uyumlu)
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(EKRAN_GENISLIK, EKRAN_YUKSEKLIK, "Kale Savunmasi - Orta Cag Fantezi (C & Raylib)");
    SetWindowMinSize(960, 560);
    SetTargetFPS(60);

    // Orani bozulmadan olcekleme icin sabit 1200x700 sanal ekran
    RenderTexture2D sanalEkran = LoadRenderTexture(EKRAN_GENISLIK, EKRAN_YUKSEKLIK);
    SetTextureFilter(sanalEkran.texture, TEXTURE_FILTER_BILINEAR);

    // 2. Oyun verilerini, fontu ve gorselleri yalnizca 1 kez yukle
    OyunVerisi oyun;
    OyunFontunuYukle(&oyun);
    OyunGorselleriniYukle(&oyun);
    OyunuSifirla(&oyun);
    oyun.durum = DURUM_BASLIK;

    // 3. Ana oyun dongusu
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        if (IsKeyPressed(KEY_F) || IsKeyPressed(KEY_F11)) {
            ToggleBorderlessWindowed();
        }

        // A. Duruma gore guncelleme
        switch (oyun.durum) {
            case DURUM_BASLIK:
                if (IsKeyPressed(KEY_ENTER) && !oyun.dalgaDosyaHatasi) {
                    OyunuSifirla(&oyun);
                    oyun.durum = DURUM_OYNANIYOR;
                }
                break;

            case DURUM_OYNANIYOR:
                OyunuGuncelle(&oyun, dt);
                break;

            case DURUM_OYUN_BITTI:
                if (IsKeyPressed(KEY_ENTER)) {
                    OyunuSifirla(&oyun);
                    oyun.durum = DURUM_OYNANIYOR;
                }
                if (IsKeyPressed(KEY_M)) {
                    OyunuSifirla(&oyun);
                    oyun.durum = DURUM_BASLIK;
                }
                break;
        }

        // B. Sanal 1200x700 tuvale ciz
        BeginTextureMode(sanalEkran);
        switch (oyun.durum) {
            case DURUM_BASLIK:
                BaslikEkraniCiz(&oyun);
                break;
            case DURUM_OYNANIYOR:
                OyunEkraniCiz(&oyun);
                break;
            case DURUM_OYUN_BITTI:
                OyunBittiEkraniCiz(&oyun);
                break;
        }
        EndTextureMode();

        // C. Sanal ekrani pencereye orantili olcekle
        BeginDrawing();
        ClearBackground((Color){ 28, 19, 13, 255 });

        float pencereG = (float)GetScreenWidth();
        float pencereY = (float)GetScreenHeight();
        float olcekX = pencereG / (float)EKRAN_GENISLIK;
        float olcekY = pencereY / (float)EKRAN_YUKSEKLIK;
        float olcek = (olcekX < olcekY) ? olcekX : olcekY;

        float hedefG = (float)EKRAN_GENISLIK * olcek;
        float hedefY = (float)EKRAN_YUKSEKLIK * olcek;
        float hedefX = (pencereG - hedefG) * 0.5f;
        float hedefYPos = (pencereY - hedefY) * 0.5f;

        Rectangle kaynak = { 0.0f, 0.0f, (float)sanalEkran.texture.width, -(float)sanalEkran.texture.height };
        Rectangle hedef  = { hedefX, hedefYPos, hedefG, hedefY };
        DrawTexturePro(sanalEkran.texture, kaynak, hedef, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);

        EndDrawing();
    }

    // 4. Bellek temizligi ve cikis
    UnloadRenderTexture(sanalEkran);
    OyunGorselleriniTemizle(&oyun);
    OyunFontunuTemizle(&oyun);
    CloseWindow();
    return 0;
}