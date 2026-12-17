#ifndef TIPLER_H
#define TIPLER_H

#include "raylib.h"  // Raylib grafik, pencere, klavye ve zaman fonksiyonlari
#include <stdbool.h> // bool, true, false veri tipleri icin

// =========================================================================
// 1. EKIP BILGILERI (EKRAN FILIGRANI - ZORUNLU)
// LoadFontEx() ile Turkce karakter destekli TTF font yuklendigi icin
// isimler tam Turkce karakterlerle ekrana yazdirilir.
// =========================================================================
#define EKIP_UYE_1 "Muzaffer Efe Topaloğlu - 26253076"
#define EKIP_UYE_2 "Ramazan İşçen - 26253056"
#define EKIP_UYE_3 "Berke Çağlar - 26253901"

// Yazi fontu ve Orta Cag sprite gorsel dosyalari
// Farkli bir font veya karakter gorseli denemek icin sadece dosya adini degistirin.
#define FONT_DOSYASI "assets/font.ttf"
#define FONT_YUKLEME_BOYUTU 48

#define GORSEL_ASKER  "assets/asker_arbalet.png"
#define GORSEL_GOBLIN "assets/goblin_hancer.png"
#define GORSEL_ORK    "assets/ork_savasci.png"
#define GORSEL_OGRE   "assets/ogre_gurz.png"

// Dusman tipi siniflandirma esikleri (Savunmada kolayca degistirilebilir)
#define OGRE_CAN_ESIGI    180     // Bu can ve uzeri dusmanlar Gurzlu Ogre sayilir
#define GOBLIN_HIZ_ESIGI  110.0f  // Bu hiz ve uzeri dusmanlar Hancerli Goblin sayilir
#define OGRE_HIZ_ESIGI    70.0f   // Bu hizin altindaki agir dusmanlar Ogre sayilir

// =========================================================================
// 2. SAVUNMADA KOLAYCA DEGISEBILECEK OYUN AYARLARI
// Hoca canli kod degisikliginde kapasite, hiz, hasar, can veya bekleme
// suresi degistirmeni isterse sadece buradaki sayilari degistirmen yeterli!
// =========================================================================
#define MAX_DUSMAN 60                // Ayni anda yonetilebilecek en fazla dusman sayisi
#define MAX_MERMI 60                 // Ekranda ayni anda bulunabilecek en fazla mermi sayisi
#define MAX_SKOR 50                  // Skor dosyasindan okunacak en fazla kayit sayisi

#define BASLANGIC_US_CANI 100        // Ana Ussun baslangic cani
#define US_HASARI 20                 // Varsayilan temel us hasari

// Dusmanin saldiri/ilerleme hizina gore kaleye verdigi hasar (Savunmada kolay degisir)
#define GOBLIN_US_HASARI 10          // Hizli Goblin (hiz >= 110): dusuk hasar
#define ORK_US_HASARI    20          // Orta Ork (70 <= hiz < 110): orta hasar
#define OGRE_US_HASARI   35          // Yavas Agir Ogre (hiz < 70): yuksek hasar

#define STANDART_MERMI_HIZ 620.0f    // SPACE ile atilan normal merminin hizi (piksel/saniye)
#define STANDART_MERMI_HASAR 40      // Normal merminin dusmana verdigi hasar
#define ATES_BEKLEME_SURESI 0.22f    // Normal atesler arasi bekleme suresi (saniye)

#define RADAR_MERMI_HIZ 780.0f       // T tusu ile atilan ozel gudumlu merminin hizi (px/sn)
#define RADAR_MERMI_HASAR 120        // Ozel gudumlu merminin dusmana verdigi hasar
#define RADAR_COOLDOWN_SURESI 5.0f   // T (Akilli Radar) bekleme suresi (saniye - foyde zorunlu)

#define DUSMAN_VURMA_SKORU 100       // Bir dusman yok edildiginde kazanilan temel skor
#define DUSMAN_HIZ_CARPANI 1.0f      // Tum dusmanlarin hizini tek yerden % artirmak icin (or: 1.5f)

// =========================================================================
// 3. PENCERE VE HARITA OLCULERI
// =========================================================================
#define EKRAN_GENISLIK 1200          // Pencere genisligi (piksel)
#define EKRAN_YUKSEKLIK 700          // Pencere yuksekligi (piksel)
#define UST_BAR_YUKSEKLIK 78         // Ust bilgi cubugunun yuksekligi (Filigran sigacak sekilde)
#define RADAR_PANEL_GENISLIK 320     // Sagdaki Bubble Sort Radar panelinin genisligi
#define OYUN_ALANI_GENISLIK (EKRAN_GENISLIK - RADAR_PANEL_GENISLIK) // Savas alani genisligi

#define KORIDOR_SAYISI 5             // Yatay koridor (serit) sayisi (1..5)
#define US_X 20.0f                   // Ana Ussun soldan X baslangici
#define US_GENISLIK 72.0f            // Ana Us duvarinin genisligi
#define OYUNCU_X 128.0f              // Savunma aracinin sabit X konumu

#define DUSMAN_GENISLIK 44.0f        // Dusman kutusunun genisligi
#define DUSMAN_YUKSEKLIK 40.0f       // Dusman kutusunun yuksekligi

// Harici veri dosyalarinin adlari
#define DALGA_DOSYASI "dalgalar.txt"
#define SKOR_DOSYASI "savunma_skorlari.txt"

// =========================================================================
// 4. OYUN DURUMLARI (En az 3 durum zorunlu: Baslik, Oynaniyor, Oyun Bitti)
// =========================================================================
typedef enum {
    DURUM_BASLIK = 0,   // Acilis ve yuksek skor ekrani
    DURUM_OYNANIYOR,    // Aktif savas ve radar ekrani
    DURUM_OYUN_BITTI    // Kazanma veya kaybetme sonuc ekrani
} OyunDurumu;

// =========================================================================
// 5. VERI YAPILARI (STRUCT) - Foydeki alan isimleri birebir kullanilmistir
// =========================================================================

// Bir dusmani ve dalgalar.txt dosyasindan okunan cikis bilgisini tutar
typedef struct {
    int id;             // Dusmanin benzersiz numarasi (1, 2, 3...)
    float x, y;         // Ekrandaki anlik X ve Y koordinatlari
    int koridor;        // 1 ile 5 arasi serit numarasi
    int can;            // Dusmanin kalan cani
    int maxCan;         // Dusmanin baslangic cani (can bari cizimi icin)
    float hiz;          // Dusmanin ilerleme hizi (piksel/saniye)
    int tehlikePuani;   // Usse yakinlik ve cana gore hesaplanan oncelik puani
    bool aktif;         // Su an ekranda hayatta mi? (true/false)
    bool radarHedefiMi; // Bubble Sort sonucunda 1. siradaki hedef mi?

    // dalgalar.txt dosyasindan gelen zamanlama bilgileri
    int dalgaNo;        // Hangi dalgada geldigi (1, 2, 3...)
    float cikisSaniyesi;// Oyunun kacinci saniyesinde sahneye cikacagi
    bool dogduMu;       // Sahneye cikisi yapildi mi?
} Dusman;

// Standart veya ozel gudumlu bir mermiyi temsil eder
typedef struct {
    float x, y;         // Merminin anlik X ve Y koordinatlari
    float hiz;          // Merminin hareket hizi (piksel/saniye)
    int hasar;          // Carptiginda verecegi hasar miktari
    bool aktif;         // Mermi su an ucus halinde mi?

    int koridor;        // Standart merminin atildigi koridor (1..5)
    bool gudumluMu;     // true ise T tusu ile atilan ozel gudumlu mermidir
    int hedefDusmanId;  // Gudumlu merminin kilitlendigi dusmanin ID'si
} Mermi;

// savunma_skorlari.txt dosyasinda saklanan bir skor satiri
typedef struct {
    int dalga;          // Ulasilan en yuksek dalga seviyesi
    int vurulan;        // Yok edilen toplam dusman sayisi
    int skor;           // Elde edilen toplam skor
} SkorKaydi;

// Tum oyun degiskenlerini tek bir yapida toplayan ana struct
typedef struct {
    OyunDurumu durum;                    // Gecerli oyun durumu (Baslik / Oynaniyor / Bitti)

    Dusman dusmanlar[MAX_DUSMAN];        // Tum dusmanlarin 1B dizisi
    int toplamDusmanSayisi;              // dalgalar.txt'den okunan gercek dusman sayisi

    Mermi mermiler[MAX_MERMI];           // Ekrandaki mermilerin 1B dizisi

    SkorKaydi skorlar[MAX_SKOR];         // Dosyadan okunan gecmis yuksek skorlar
    int skorSayisi;                      // Gecerli skor kaydi adedi

    Dusman radarListesi[MAX_DUSMAN];     // Sagdaki Radar panelinde gosterilen aktif dusmanlar
    int radarListeSayisi;                // Ekranda su an aktif olan dusman sayisi
    bool radarSiraliMod;                 // TAB ile degisir: false=Ham Liste, true=Bubble Sort
    bool tehlikeyeGoreSirala;            // K ile degisir: true=Tehlike Puani, false=Usse Mesafe

    int oyuncuKoridor;                   // Savunma aracinin bulundugu koridor (1..5)
    int usCani;                          // Ana Ussun kalan cani
    int toplamSkor;                      // Anlik toplam skor
    int vurulanDusman;                   // Vurulan dusman sayaci
    int ulasilanDalga;                   // Su ana kadar sahneye cikan en buyuk DalgaNo
    float gecenSure;                     // Oyun ici gercek zamanli kronometre (saniye)
    float atesBekleme;                   // Normal ates cooldown sayaci
    float radarBekleme;                  // T (Akilli Radar) 5 saniyelik cooldown sayaci

    bool kazandiMi;                      // Tum dalgalar temizlendiyse true
    bool skorKaydedildiMi;               // Oyun bittiginde skorun tek sefer yazilmasi icin
    bool dalgaDosyaHatasi;               // dalgalar.txt bulunamazsa kullaniciya uyari icin

    // Ozel TTF font (LoadFontEx ile oyun basinda 1 kez yuklenir, kapanista temizlenir)
    Font oyunFontu;
    bool ozelFontYuklendi;

    // Orta Cag fantezi sprite dokulari (LoadTexture ile 1 kez yuklenir, kapanista temizlenir)
    Texture2D texAsker;
    Texture2D texGoblin;
    Texture2D texOrk;
    Texture2D texOgre;
    bool gorsellerYuklendi;
} OyunVerisi;

// =========================================================================
// 6. FONKSIYON PROTOTIPLERI (Modul modul ayrilmistir)
// =========================================================================

// --- Yardimci Koordinat Fonksiyonu (oyun_mantigi.c) ---
float KoridorMerkezY(int koridor);

// --- Dosya Islemleri ve Bubble Sort (dosya_ve_siralama.c) ---
bool SiralamaTakasGerekliMi(Dusman a, Dusman b, bool tehlikeyeGore);
bool DalgalariOku(const char *dosyaAdi, Dusman dusmanlar[], int *toplamDusman);
int SkorlariOku(const char *dosyaAdi, SkorKaydi skorlar[], int maxSkor);
void SkorlariYaz(const char *dosyaAdi, const SkorKaydi skorlar[], int skorSayisi);
void YeniSkoruKaydet(OyunVerisi *oyun);
void DusmanlariBubbleSortSirala(Dusman liste[], int elemanSayisi, bool tehlikeyeGore);
void SkorlariBubbleSortSirala(SkorKaydi skorlar[], int elemanSayisi);

// --- Oyun Mantigi ve Zorunlu Pointer Fonksiyonu (oyun_mantigi.c) ---
int DusmanUsHasariHesapla(const Dusman *d);
int TehlikePuaniHesapla(const Dusman *d);
int DusmanSkoruHesapla(const Dusman *d);
void HasarVer(Dusman *hedef, Mermi *m, int *toplamSkor);
void OyunuSifirla(OyunVerisi *oyun);
void OyunuGuncelle(OyunVerisi *oyun, float dt);

// --- Arayuz, Font, Gorsel ve Cizim Fonksiyonlari (arayuz_cizim.c) ---
void OyunFontunuYukle(OyunVerisi *oyun);
void OyunFontunuTemizle(OyunVerisi *oyun);
void OyunGorselleriniYukle(OyunVerisi *oyun);
void OyunGorselleriniTemizle(OyunVerisi *oyun);
void YaziCiz(Font font, const char *metin, int x, int y, int boyut, Color renk);
Texture2D DusmanGorseliSec(const OyunVerisi *oyun, const Dusman *d);
const char *DusmanKisaAdi(const Dusman *d);
Color DusmanRengiSec(const Dusman *d);
void FiligranCiz(Font font);
void BaslikEkraniCiz(const OyunVerisi *oyun);
void OyunEkraniCiz(const OyunVerisi *oyun);
void OyunBittiEkraniCiz(const OyunVerisi *oyun);

#endif
