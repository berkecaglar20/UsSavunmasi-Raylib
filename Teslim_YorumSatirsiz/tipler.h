#ifndef TIPLER_H
#define TIPLER_H

#include "raylib.h"
#include <stdbool.h>

#define EKIP_UYE_1 "Muzaffer Efe Topaloğlu - 26253076"
#define EKIP_UYE_2 "Ramazan İşçen - 26253056"
#define EKIP_UYE_3 "Berke Çağlar - 26253901"

#define FONT_DOSYASI "assets/font.ttf"
#define FONT_YUKLEME_BOYUTU 48

#define GORSEL_ASKER  "assets/asker_arbalet.png"
#define GORSEL_GOBLIN "assets/goblin_hancer.png"
#define GORSEL_ORK    "assets/ork_savasci.png"
#define GORSEL_OGRE   "assets/ogre_gurz.png"

#define OGRE_CAN_ESIGI    180
#define GOBLIN_HIZ_ESIGI  110.0f
#define OGRE_HIZ_ESIGI    70.0f

#define MAX_DUSMAN 60
#define MAX_MERMI 60
#define MAX_SKOR 50

#define BASLANGIC_US_CANI 100
#define US_HASARI 20

#define GOBLIN_US_HASARI 10
#define ORK_US_HASARI    20
#define OGRE_US_HASARI   35

#define STANDART_MERMI_HIZ 620.0f
#define STANDART_MERMI_HASAR 40
#define ATES_BEKLEME_SURESI 0.22f

#define RADAR_MERMI_HIZ 780.0f
#define RADAR_MERMI_HASAR 120
#define RADAR_COOLDOWN_SURESI 5.0f

#define DUSMAN_VURMA_SKORU 100
#define DUSMAN_HIZ_CARPANI 1.0f

#define EKRAN_GENISLIK 1200
#define EKRAN_YUKSEKLIK 700
#define UST_BAR_YUKSEKLIK 78
#define RADAR_PANEL_GENISLIK 320
#define OYUN_ALANI_GENISLIK (EKRAN_GENISLIK - RADAR_PANEL_GENISLIK)

#define KORIDOR_SAYISI 5
#define US_X 20.0f
#define US_GENISLIK 72.0f
#define OYUNCU_X 128.0f

#define DUSMAN_GENISLIK 44.0f
#define DUSMAN_YUKSEKLIK 40.0f

#define DALGA_DOSYASI "dalgalar.txt"
#define SKOR_DOSYASI "savunma_skorlari.txt"

typedef enum {
    DURUM_BASLIK = 0,
    DURUM_OYNANIYOR,
    DURUM_OYUN_BITTI
} OyunDurumu;

typedef struct {
    int id;
    float x, y;
    int koridor;
    int can;
    int maxCan;
    float hiz;
    int tehlikePuani;
    bool aktif;
    bool radarHedefiMi;

    int dalgaNo;
    float cikisSaniyesi;
    bool dogduMu;
} Dusman;

typedef struct {
    float x, y;
    float hiz;
    int hasar;
    bool aktif;

    int koridor;
    bool gudumluMu;
    int hedefDusmanId;
} Mermi;

typedef struct {
    int dalga;
    int vurulan;
    int skor;
} SkorKaydi;

typedef struct {
    OyunDurumu durum;

    Dusman dusmanlar[MAX_DUSMAN];
    int toplamDusmanSayisi;

    Mermi mermiler[MAX_MERMI];

    SkorKaydi skorlar[MAX_SKOR];
    int skorSayisi;

    Dusman radarListesi[MAX_DUSMAN];
    int radarListeSayisi;
    bool radarSiraliMod;
    bool tehlikeyeGoreSirala;

    int oyuncuKoridor;
    int usCani;
    int toplamSkor;
    int vurulanDusman;
    int ulasilanDalga;
    float gecenSure;
    float atesBekleme;
    float radarBekleme;

    bool kazandiMi;
    bool skorKaydedildiMi;
    bool dalgaDosyaHatasi;

    Font oyunFontu;
    bool ozelFontYuklendi;

    Texture2D texAsker;
    Texture2D texGoblin;
    Texture2D texOrk;
    Texture2D texOgre;
    bool gorsellerYuklendi;
} OyunVerisi;

float KoridorMerkezY(int koridor);

bool SiralamaTakasGerekliMi(Dusman a, Dusman b, bool tehlikeyeGore);
bool DalgalariOku(const char *dosyaAdi, Dusman dusmanlar[], int *toplamDusman);
int SkorlariOku(const char *dosyaAdi, SkorKaydi skorlar[], int maxSkor);
void SkorlariYaz(const char *dosyaAdi, const SkorKaydi skorlar[], int skorSayisi);
void YeniSkoruKaydet(OyunVerisi *oyun);
void DusmanlariBubbleSortSirala(Dusman liste[], int elemanSayisi, bool tehlikeyeGore);
void SkorlariBubbleSortSirala(SkorKaydi skorlar[], int elemanSayisi);

int DusmanUsHasariHesapla(const Dusman *d);
int TehlikePuaniHesapla(const Dusman *d);
int DusmanSkoruHesapla(const Dusman *d);
void HasarVer(Dusman *hedef, Mermi *m, int *toplamSkor);
void OyunuSifirla(OyunVerisi *oyun);
void OyunuGuncelle(OyunVerisi *oyun, float dt);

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
