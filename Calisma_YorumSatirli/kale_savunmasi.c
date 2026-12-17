// KALE SAVUNMASI: GOLGELERE KARSI (C & Raylib - Alternatif 3)
// Ekip: Muzaffer Efe Topaloglu (26253076) | Ramazan Iscen (26253056) | Berke Caglar (26253901)

#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>
#include <math.h>

// =========================================================================
// 1. AYARLAR, EKIP FILIGRANI VE RENKLER (Savunmada buradan kolayca degisir)
// =========================================================================
#define EKIP_UYE_1 "Muzaffer Efe Topaloğlu - 26253076"
#define EKIP_UYE_2 "Ramazan İşçen - 26253056"
#define EKIP_UYE_3 "Berke Çağlar - 26253901"

#define FONT_DOSYASI  "assets/font.ttf"
#define GORSEL_ASKER  "assets/asker_arbalet.png"
#define GORSEL_GOBLIN "assets/goblin_hancer.png"
#define GORSEL_ORK    "assets/ork_savasci.png"
#define GORSEL_OGRE   "assets/ogre_gurz.png"
#define DALGA_DOSYASI "dalgalar.txt"
#define SKOR_DOSYASI  "savunma_skorlari.txt"

#define OGRE_CAN_ESIGI    180
#define GOBLIN_HIZ_ESIGI  110.0f
#define OGRE_HIZ_ESIGI    70.0f

#define MAX_DUSMAN 60
#define MAX_MERMI  60
#define MAX_SKOR   50

#define BASLANGIC_US_CANI    100
#define GOBLIN_US_HASARI     10     // Hizli Goblin -> az hasar
#define ORK_US_HASARI        20     // Orta Ork -> orta hasar
#define OGRE_US_HASARI       35     // Yavas Agir Ogre -> yuksek hasar

#define STANDART_MERMI_HIZ   620.0f
#define STANDART_MERMI_HASAR 40
#define ATES_BEKLEME_SURESI  0.22f
#define RADAR_MERMI_HIZ      780.0f
#define RADAR_MERMI_HASAR    120
#define RADAR_COOLDOWN_SURESI 5.0f  // T ozel saldiri bekleme suresi (sn)
#define DUSMAN_VURMA_SKORU   100

#define EKRAN_GENISLIK       1200
#define EKRAN_YUKSEKLIK      700
#define UST_BAR_YUKSEKLIK    78
#define RADAR_PANEL_GENISLIK 320
#define OYUN_ALANI_GENISLIK  (EKRAN_GENISLIK - RADAR_PANEL_GENISLIK)
#define KORIDOR_SAYISI       5
#define US_X                 20.0f
#define US_GENISLIK          72.0f
#define OYUNCU_X             128.0f
#define DUSMAN_GENISLIK      44.0f
#define DUSMAN_YUKSEKLIK     40.0f

#define RENK_MESE_KOYU     (Color){ 40, 27, 19, 255 }
#define RENK_MESE_ORTA     (Color){ 64, 43, 29, 255 }
#define RENK_MESE_ACIK     (Color){ 92, 62, 41, 255 }
#define RENK_PIRINC_ALTIN  (Color){ 198, 160, 82, 255 }
#define RENK_PARSOMEN      (Color){ 232, 217, 184, 255 }
#define RENK_PARSOMEN_KOYU (Color){ 214, 195, 156, 255 }
#define RENK_MUREKKEP      (Color){ 48, 32, 22, 255 }
#define RENK_MUREKKEP_SILIK (Color){ 105, 82, 60, 255 }

// =========================================================================
// 2. VERI YAPILARI (enum & struct)
// =========================================================================
typedef enum {
    DURUM_BASLIK = 0,
    DURUM_OYNANIYOR,
    DURUM_OYUN_BITTI
} OyunDurumu;

typedef struct {
    int id;
    float x, y;
    int koridor;        // 1..5 serit numarasi
    int can, maxCan;
    float hiz;          // px/sn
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
    int dalga, vurulan, skor;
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
    bool radarSiraliMod;      // TAB: Ham <-> Bubble Sort
    bool tehlikeyeGoreSirala; // K: Tehlike Puani <-> Kaleye Mesafe
    int oyuncuKoridor, usCani, toplamSkor, vurulanDusman, ulasilanDalga;
    float gecenSure, atesBekleme, radarBekleme;
    bool kazandiMi, skorKaydedildiMi, dalgaDosyaHatasi;
    Font oyunFontu;
    bool ozelFontYuklendi;
    Texture2D texAsker, texGoblin, texOrk, texOgre;
    bool gorsellerYuklendi;
} OyunVerisi;

// =========================================================================
// 3. YARDIMCI VE KURAL FONKSIYONLARI (Canli degisiklik icin en ustte)
// =========================================================================
static float KoridorMerkezY(int koridor) {
    float korYuk = (float)(EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK) / (float)KORIDOR_SAYISI;
    return (float)UST_BAR_YUKSEKLIK + ((float)(koridor - 1) + 0.5f) * korYuk;
}

static int DusmanUsHasariHesapla(const Dusman *d) {
    if (d->hiz >= GOBLIN_HIZ_ESIGI) return GOBLIN_US_HASARI;
    if (d->hiz < OGRE_HIZ_ESIGI || d->maxCan >= OGRE_CAN_ESIGI) return OGRE_US_HASARI;
    return ORK_US_HASARI;
}

static int TehlikePuaniHesapla(const Dusman *d) {
    float mesafe = d->x - (US_X + US_GENISLIK);
    if (mesafe < 0.0f) mesafe = 0.0f;
    return (int)(OYUN_ALANI_GENISLIK - mesafe) + (d->can / 2) + DusmanUsHasariHesapla(d) * 3;
}

static bool SiralamaTakasGerekliMi(Dusman a, Dusman b, bool tehlikeyeGore) {
    if (tehlikeyeGore) return (a.tehlikePuani < b.tehlikePuani); // Tehlike: Buyukten kucuge
    return (a.x > b.x);                                        // Mesafe : Kucukten buyuge
}

// =========================================================================
// 4. BUBBLE SORT VE DOSYA ISLEMLERI (dalgalar.txt / savunma_skorlari.txt)
// =========================================================================
static void DusmanlariBubbleSortSirala(Dusman liste[], int n, bool tehlikeyeGore) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (SiralamaTakasGerekliMi(liste[j], liste[j + 1], tehlikeyeGore)) {
                Dusman gecici = liste[j];
                liste[j] = liste[j + 1];
                liste[j + 1] = gecici;
            }
        }
    }
}

static void SkorlariBubbleSortSirala(SkorKaydi skorlar[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (skorlar[j].skor < skorlar[j + 1].skor) {
                SkorKaydi gecici = skorlar[j];
                skorlar[j] = skorlar[j + 1];
                skorlar[j + 1] = gecici;
            }
        }
    }
}

static bool DalgalariOku(const char *dosyaAdi, Dusman dusmanlar[], int *toplamDusman) {
    FILE *dosya = fopen(dosyaAdi, "r");
    *toplamDusman = 0;
    if (dosya == NULL) return false;

    int dalgaNo, koridor, can;
    float cikisSaniyesi, hiz;
    while (*toplamDusman < MAX_DUSMAN &&
           fscanf(dosya, "%d %f %d %d %f", &dalgaNo, &cikisSaniyesi, &koridor, &can, &hiz) == 5) {
        if (koridor < 1) koridor = 1;
        if (koridor > KORIDOR_SAYISI) koridor = KORIDOR_SAYISI;
        if (can < 10) can = 10;
        if (hiz < 10.0f) hiz = 10.0f;

        int idx = *toplamDusman;
        dusmanlar[idx] = (Dusman){
            .id = idx + 1, .x = (float)OYUN_ALANI_GENISLIK - 20.0f, .y = KoridorMerkezY(koridor),
            .koridor = koridor, .can = can, .maxCan = can, .hiz = hiz,
            .dalgaNo = dalgaNo, .cikisSaniyesi = cikisSaniyesi
        };
        (*toplamDusman)++;
    }
    fclose(dosya);
    return (*toplamDusman > 0);
}

static int SkorlariOku(const char *dosyaAdi, SkorKaydi skorlar[], int maxSkor) {
    FILE *dosya = fopen(dosyaAdi, "r");
    if (dosya == NULL) return 0;
    int sayac = 0;
    while (sayac < maxSkor &&
           fscanf(dosya, "%d %d %d", &skorlar[sayac].dalga, &skorlar[sayac].vurulan, &skorlar[sayac].skor) == 3) {
        sayac++;
    }
    fclose(dosya);
    SkorlariBubbleSortSirala(skorlar, sayac);
    return sayac;
}

static void YeniSkoruKaydet(OyunVerisi *oyun) {
    if (oyun->skorKaydedildiMi) return;
    SkorKaydi yeni = { oyun->ulasilanDalga, oyun->vurulanDusman, oyun->toplamSkor };

    if (oyun->skorSayisi < MAX_SKOR) {
        oyun->skorlar[oyun->skorSayisi++] = yeni;
    } else if (yeni.skor > oyun->skorlar[MAX_SKOR - 1].skor) {
        oyun->skorlar[MAX_SKOR - 1] = yeni;
    }

    SkorlariBubbleSortSirala(oyun->skorlar, oyun->skorSayisi);
    FILE *dosya = fopen(SKOR_DOSYASI, "w");
    if (dosya != NULL) {
        for (int i = 0; i < oyun->skorSayisi; i++) {
            fprintf(dosya, "%d %d %d\n", oyun->skorlar[i].dalga, oyun->skorlar[i].vurulan, oyun->skorlar[i].skor);
        }
        fclose(dosya);
    }
    oyun->skorKaydedildiMi = true;
}

// =========================================================================
// 5. OYUN MANTIGI VE ZORUNLU POINTER FONKSIYONU (HasarVer)
// =========================================================================
void HasarVer(Dusman *hedef, Mermi *m, int *toplamSkor) {
    if (hedef == NULL || m == NULL || toplamSkor == NULL) return;
    hedef->can -= m->hasar;
    m->aktif = false;
    if (hedef->can <= 0) {
        hedef->can = 0;
        hedef->aktif = false;
        hedef->radarHedefiMi = false;
        *toplamSkor += DUSMAN_VURMA_SKORU + (hedef->maxCan / 2);
    }
}

static void OyunuSifirla(OyunVerisi *oyun) {
    oyun->oyuncuKoridor = 3;
    oyun->usCani = BASLANGIC_US_CANI;
    oyun->toplamSkor = 0;
    oyun->vurulanDusman = 0;
    oyun->ulasilanDalga = 1;
    oyun->gecenSure = 0.0f;
    oyun->atesBekleme = 0.0f;
    oyun->radarBekleme = 0.0f;
    oyun->radarListeSayisi = 0;
    oyun->radarSiraliMod = true;
    oyun->tehlikeyeGoreSirala = true;
    oyun->kazandiMi = false;
    oyun->skorKaydedildiMi = false;

    for (int i = 0; i < MAX_MERMI; i++) oyun->mermiler[i].aktif = false;
    oyun->dalgaDosyaHatasi = !DalgalariOku(DALGA_DOSYASI, oyun->dusmanlar, &oyun->toplamDusmanSayisi);
    oyun->skorSayisi = SkorlariOku(SKOR_DOSYASI, oyun->skorlar, MAX_SKOR);
}

static void MermiOlustur(OyunVerisi *oyun, bool gudumlu, int hedefId) {
    for (int i = 0; i < MAX_MERMI; i++) {
        if (!oyun->mermiler[i].aktif) {
            oyun->mermiler[i] = (Mermi){
                .x = OYUNCU_X + 26.0f,
                .y = KoridorMerkezY(oyun->oyuncuKoridor),
                .hiz = gudumlu ? RADAR_MERMI_HIZ : STANDART_MERMI_HIZ,
                .hasar = gudumlu ? RADAR_MERMI_HASAR : STANDART_MERMI_HASAR,
                .aktif = true,
                .koridor = oyun->oyuncuKoridor,
                .gudumluMu = gudumlu,
                .hedefDusmanId = hedefId
            };
            break;
        }
    }
}

static void OzelRadarAtesiEt(OyunVerisi *oyun) {
    if (oyun->radarBekleme > 0.0f) return;

    Dusman sirali[MAX_DUSMAN];
    int n = 0;
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        if (oyun->dusmanlar[i].aktif) sirali[n++] = oyun->dusmanlar[i];
    }
    if (n == 0) return;

    DusmanlariBubbleSortSirala(sirali, n, oyun->tehlikeyeGoreSirala);
    MermiOlustur(oyun, true, sirali[0].id);
    oyun->radarBekleme = RADAR_COOLDOWN_SURESI;
}

static void OyunuGuncelle(OyunVerisi *oyun, float dt) {
    oyun->gecenSure += dt;
    if (oyun->atesBekleme > 0.0f) oyun->atesBekleme -= dt;
    if (oyun->radarBekleme > 0.0f) oyun->radarBekleme -= dt;
    if (oyun->radarBekleme < 0.0f) oyun->radarBekleme = 0.0f;

    // Klavye kontrolleri
    if ((IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) && oyun->oyuncuKoridor > 1) oyun->oyuncuKoridor--;
    if ((IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) && oyun->oyuncuKoridor < KORIDOR_SAYISI) oyun->oyuncuKoridor++;
    if (IsKeyDown(KEY_SPACE) && oyun->atesBekleme <= 0.0f) {
        MermiOlustur(oyun, false, -1);
        oyun->atesBekleme = ATES_BEKLEME_SURESI;
    }
    if (IsKeyPressed(KEY_T)) OzelRadarAtesiEt(oyun);
    if (IsKeyPressed(KEY_TAB)) oyun->radarSiraliMod = !oyun->radarSiraliMod;
    if (IsKeyPressed(KEY_K)) oyun->tehlikeyeGoreSirala = !oyun->tehlikeyeGoreSirala;

    // Dusman cikis ve hareket guncellemesi
    int kalanDusman = 0;
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        Dusman *d = &oyun->dusmanlar[i];
        if (!d->dogduMu && oyun->gecenSure >= d->cikisSaniyesi) {
            d->dogduMu = true;
            d->aktif = true;
            if (d->dalgaNo > oyun->ulasilanDalga) oyun->ulasilanDalga = d->dalgaNo;
        }
        if (!d->dogduMu || d->aktif) kalanDusman++;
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

    // Mermi hareketi ve carpisma kontrolu
    for (int i = 0; i < MAX_MERMI; i++) {
        Mermi *m = &oyun->mermiler[i];
        if (!m->aktif) continue;

        if (m->gudumluMu) {
            Dusman *hedef = NULL;
            for (int j = 0; j < oyun->toplamDusmanSayisi; j++) {
                if (oyun->dusmanlar[j].aktif && oyun->dusmanlar[j].id == m->hedefDusmanId) {
                    hedef = &oyun->dusmanlar[j];
                    break;
                }
            }
            if (hedef == NULL) { m->aktif = false; continue; }

            float dx = hedef->x - m->x, dy = hedef->y - m->y;
            float mesafe = sqrtf(dx * dx + dy * dy);
            if (mesafe < 24.0f) {
                HasarVer(hedef, m, &oyun->toplamSkor);
                if (!hedef->aktif) oyun->vurulanDusman++;
            } else {
                m->x += (dx / mesafe) * m->hiz * dt;
                m->y += (dy / mesafe) * m->hiz * dt;
            }
        } else {
            m->x += m->hiz * dt;
            if (m->x > OYUN_ALANI_GENISLIK) { m->aktif = false; continue; }

            Rectangle mermiKutu = { m->x - 8.0f, m->y - 4.0f, 16.0f, 8.0f };
            for (int j = 0; j < oyun->toplamDusmanSayisi; j++) {
                Dusman *d = &oyun->dusmanlar[j];
                if (!d->aktif || d->koridor != m->koridor) continue;
                Rectangle dusmanKutu = { d->x - DUSMAN_GENISLIK / 2.0f, d->y - DUSMAN_YUKSEKLIK / 2.0f, DUSMAN_GENISLIK, DUSMAN_YUKSEKLIK };
                if (CheckCollisionRecs(mermiKutu, dusmanKutu)) {
                    HasarVer(d, m, &oyun->toplamSkor);
                    if (!d->aktif) oyun->vurulanDusman++;
                    break;
                }
            }
        }
    }

    // Radar listesini guncelle ve Bubble Sort ile 1. hedefi isaretle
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
        int hedefId = oyun->radarListesi[0].id;
        for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
            if (oyun->dusmanlar[i].aktif && oyun->dusmanlar[i].id == hedefId) {
                oyun->dusmanlar[i].radarHedefiMi = true;
                break;
            }
        }
    }

    // Oyun bitti kontrolu
    if (oyun->usCani <= 0 || (kalanDusman == 0 && oyun->toplamDusmanSayisi > 0)) {
        oyun->kazandiMi = (oyun->usCani > 0);
        oyun->durum = DURUM_OYUN_BITTI;
        YeniSkoruKaydet(oyun);
    }
}

// =========================================================================
// 6. FONT VE SPRITE KAYNAK YONETIMI (Oyun basinda 1 kez yuklenir)
// =========================================================================
static void KaynaklariYukle(OyunVerisi *oyun) {
    int kodlar[107], adet = 0;
    for (int c = 32; c <= 126; c++) kodlar[adet++] = c;
    int tr[12] = { 0x00C7,0x00E7, 0x011E,0x011F, 0x0130,0x0131, 0x00D6,0x00F6, 0x015E,0x015F, 0x00DC,0x00FC };
    for (int i = 0; i < 12; i++) kodlar[adet++] = tr[i];

    if (FileExists(FONT_DOSYASI)) {
        oyun->oyunFontu = LoadFontEx(FONT_DOSYASI, 48, kodlar, adet);
        SetTextureFilter(oyun->oyunFontu.texture, TEXTURE_FILTER_BILINEAR);
        oyun->ozelFontYuklendi = true;
    } else {
        oyun->oyunFontu = GetFontDefault();
        oyun->ozelFontYuklendi = false;
    }

    if (FileExists(GORSEL_ASKER) && FileExists(GORSEL_GOBLIN) &&
        FileExists(GORSEL_ORK) && FileExists(GORSEL_OGRE)) {
        oyun->texAsker  = LoadTexture(GORSEL_ASKER);
        oyun->texGoblin = LoadTexture(GORSEL_GOBLIN);
        oyun->texOrk    = LoadTexture(GORSEL_ORK);
        oyun->texOgre   = LoadTexture(GORSEL_OGRE);
        oyun->gorsellerYuklendi = true;
    } else {
        oyun->gorsellerYuklendi = false;
    }
}

static void KaynaklariTemizle(OyunVerisi *oyun) {
    if (oyun->gorsellerYuklendi) {
        UnloadTexture(oyun->texAsker);
        UnloadTexture(oyun->texGoblin);
        UnloadTexture(oyun->texOrk);
        UnloadTexture(oyun->texOgre);
    }
    if (oyun->ozelFontYuklendi) UnloadFont(oyun->oyunFontu);
}

// =========================================================================
// 7. ARAYUZ VE CIZIM FONKSIYONLARI
// =========================================================================
static void YaziCiz(Font font, const char *metin, int x, int y, int boyut, Color renk) {
    DrawTextEx(font, metin, (Vector2){ (float)x, (float)y }, (float)boyut, 1.0f, renk);
}

static Texture2D DusmanGorseliSec(const OyunVerisi *oyun, const Dusman *d) {
    if (d->maxCan >= OGRE_CAN_ESIGI || d->hiz < OGRE_HIZ_ESIGI) return oyun->texOgre;
    if (d->hiz >= GOBLIN_HIZ_ESIGI) return oyun->texGoblin;
    return oyun->texOrk;
}

static const char *DusmanKisaAdi(const Dusman *d) {
    if (d->maxCan >= OGRE_CAN_ESIGI || d->hiz < OGRE_HIZ_ESIGI) return "OGRE";
    if (d->hiz >= GOBLIN_HIZ_ESIGI) return "GOBLIN";
    return "ORK";
}

static void AhsapPanelCiz(int x, int y, int g, int yuks, Color icRenk) {
    DrawRectangle(x, y, g, yuks, icRenk);
    DrawRectangleLinesEx((Rectangle){ (float)x, (float)y, (float)g, (float)yuks }, 3.0f, RENK_MESE_ACIK);
    DrawRectangleLines((int)x + 3, (int)y + 3, g - 6, yuks - 6, RENK_PIRINC_ALTIN);
}

static void FiligranCiz(Font font) {
    int kx = EKRAN_GENISLIK - 296, ky = 8;
    DrawRectangle(kx, ky, 286, 62, (Color){ 28, 19, 13, 240 });
    DrawRectangleLines(kx, ky, 286, 62, RENK_PIRINC_ALTIN);
    YaziCiz(font, EKIP_UYE_1, kx + 10, ky + 5, 15, RENK_PARSOMEN);
    YaziCiz(font, EKIP_UYE_2, kx + 10, ky + 23, 15, RENK_PARSOMEN);
    YaziCiz(font, EKIP_UYE_3, kx + 10, ky + 41, 15, RENK_PARSOMEN);
}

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
        int sy = y + 80 + i * 26;
        Color renk = (i == 0) ? (Color){ 152, 42, 24, 255 } : RENK_MUREKKEP;
        if (i == 0) DrawRectangle(x + 14, sy - 3, genislik - 28, 24, (Color){ 214, 186, 120, 150 });
        YaziCiz(f, TextFormat("#%d", i + 1), x + 28, sy, 18, renk);
        YaziCiz(f, TextFormat("%d", oyun->skorlar[i].dalga), x + 122, sy, 18, renk);
        YaziCiz(f, TextFormat("%d", oyun->skorlar[i].vurulan), x + 228, sy, 18, renk);
        YaziCiz(f, TextFormat("%d", oyun->skorlar[i].skor), x + 335, sy, 18, renk);
    }
}

static void BaslikEkraniCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;
    ClearBackground(RENK_MESE_KOYU);

    YaziCiz(f, "KALE SAVUNMASI: GÖLGELERE KARŞI", 105, 30, 40, RENK_PIRINC_ALTIN);
    YaziCiz(f, "Orta Çağ Fantezi Strateji & Aksiyon (C & Raylib)", 105, 78, 21, RENK_PARSOMEN);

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
            DrawTexturePro(ikonlar[i], src, (Rectangle){ (float)ix + 12, 366, 72, 72 }, (Vector2){ 0, 0 }, 0.0f, WHITE);
            YaziCiz(f, adlar[i], ix + 1, 444, 14, RENK_MUREKKEP);
        }
    }

    YuksekSkorTablosuCiz(oyun, 620, 130, 470);

    if (oyun->dalgaDosyaHatasi) {
        AhsapPanelCiz(210, 545, 780, 58, (Color){ 115, 28, 24, 245 });
        YaziCiz(f, "HATA: dalgalar.txt bulunamadı! Exe ile aynı klasöre koyun.", 245, 562, 22, WHITE);
    } else {
        AhsapPanelCiz(330, 545, 540, 62, RENK_MESE_ORTA);
        YaziCiz(f, "SAVUNMAYA BAŞLA  [ENTER]", 405, 562, 28, RENK_PIRINC_ALTIN);
    }
    FiligranCiz(f);
}

static void RadarPaneliCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;
    int px = OYUN_ALANI_GENISLIK, py = UST_BAR_YUKSEKLIK;
    int pw = RADAR_PANEL_GENISLIK, ph = EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK;

    DrawRectangle(px, py, pw, ph, RENK_MESE_KOYU);
    DrawRectangle(px + 8, py + 8, pw - 16, ph - 16, RENK_PARSOMEN);
    DrawRectangleLines(px + 8, py + 8, pw - 16, ph - 16, RENK_MESE_ACIK);
    DrawLine(px, py, px, EKRAN_YUKSEKLIK, RENK_PIRINC_ALTIN);

    YaziCiz(f, "GÖZCÜ PARŞÖMENİ", px + 56, py + 16, 21, RENK_MUREKKEP);
    Color modRenk = oyun->radarSiraliMod ? (Color){ 42, 108, 52, 255 } : (Color){ 156, 86, 28, 255 };
    DrawRectangle(px + 16, py + 46, pw - 32, 30, modRenk);
    YaziCiz(f, oyun->radarSiraliMod ? "MOD: BUBBLE SORT (SIRALI)" : "MOD: HAM LİSTE (SIRASIZ)", px + 34, py + 52, 17, WHITE);
    YaziCiz(f, oyun->tehlikeyeGoreSirala ? "Kriter [K]: Tehlike Puanı (Azalan)" : "Kriter [K]: Kaleye Mesafe (Artan)", px + 18, py + 84, 15, RENK_MUREKKEP);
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
        if (oyun->radarSiraliMod && i == 0) DrawRectangle(px + 14, sy - 3, pw - 28, 24, (Color){ 152, 34, 28, 235 });
        else if (i % 2 == 1) DrawRectangle(px + 14, sy - 3, pw - 28, 24, RENK_PARSOMEN_KOYU);

        Color yaziRenk = (oyun->radarSiraliMod && i == 0) ? (Color){ 255, 238, 175, 255 } : RENK_MUREKKEP;
        YaziCiz(f, TextFormat("#%d", d->id), px + 18, sy, 15, yaziRenk);
        YaziCiz(f, DusmanKisaAdi(d), px + 54, sy, 14, yaziRenk);
        YaziCiz(f, TextFormat("K%d", d->koridor), px + 118, sy, 15, yaziRenk);
        YaziCiz(f, TextFormat("%d", (int)d->x), px + 158, sy, 15, yaziRenk);
        YaziCiz(f, TextFormat("%d", d->can), px + 204, sy, 15, yaziRenk);
        YaziCiz(f, TextFormat("%d", d->tehlikePuani), px + 254, sy, 15, yaziRenk);
    }
    if (oyun->radarListeSayisi == 0) YaziCiz(f, "Ufuk temiz - Düşman bekleniyor", px + 36, tabloY + 50, 17, RENK_MUREKKEP_SILIK);

    int cdY = EKRAN_YUKSEKLIK - 68;
    if (oyun->radarBekleme <= 0.0f) {
        DrawRectangle(px + 18, cdY, pw - 36, 42, (Color){ 42, 112, 52, 255 });
        YaziCiz(f, "[T] BÜYÜLÜ OK HAZIR!", px + 56, cdY + 10, 19, WHITE);
    } else {
        float doluluk = 1.0f - (oyun->radarBekleme / RADAR_COOLDOWN_SURESI);
        DrawRectangle(px + 18, cdY, pw - 36, 42, RENK_MESE_KOYU);
        DrawRectangle(px + 18, cdY, (int)((pw - 36) * doluluk), 42, (Color){ 176, 94, 28, 255 });
        YaziCiz(f, TextFormat("[T] HAZIRLANIYOR: %.1f sn", oyun->radarBekleme), px + 44, cdY + 10, 18, RENK_PARSOMEN);
    }
    DrawRectangleLinesEx((Rectangle){ (float)px + 18, (float)cdY, (float)pw - 36, 42 }, 2.0f, RENK_PIRINC_ALTIN);
}

static void OyunEkraniCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;
    ClearBackground(RENK_MESE_KOYU);

    // 1. Ust HUD cubugu ve Kale cani
    DrawRectangle(0, 0, EKRAN_GENISLIK, UST_BAR_YUKSEKLIK, RENK_MESE_KOYU);
    DrawRectangle(0, UST_BAR_YUKSEKLIK - 3, EKRAN_GENISLIK, 3, RENK_PIRINC_ALTIN);
    YaziCiz(f, TextFormat("DALGA: %d", oyun->ulasilanDalga), 18, 26, 23, RENK_PIRINC_ALTIN);
    YaziCiz(f, TextFormat("SÜRE: %.1f sn", oyun->gecenSure), 150, 27, 21, RENK_PARSOMEN);
    YaziCiz(f, TextFormat("SKOR: %d", oyun->toplamSkor), 315, 26, 23, GOLD);
    YaziCiz(f, TextFormat("VURULAN: %d/%d", oyun->vurulanDusman, oyun->toplamDusmanSayisi), 460, 28, 19, (Color){ 158, 218, 118, 255 });

    YaziCiz(f, "KALE:", 625, 27, 20, RENK_PARSOMEN);
    float canOrani = (float)oyun->usCani / (float)BASLANGIC_US_CANI;
    DrawRectangle(690, 25, 192, 26, (Color){ 52, 22, 18, 255 });
    DrawRectangle(690, 25, (int)(192 * canOrani), 26, (canOrani > 0.35f) ? (Color){ 72, 158, 62, 255 } : (Color){ 185, 45, 38, 255 });
    DrawRectangleLinesEx((Rectangle){ 690, 25, 192, 26 }, 2.0f, RENK_PIRINC_ALTIN);
    YaziCiz(f, TextFormat("%d%%", oyun->usCani), 766, 28, 19, WHITE);

    // 2. 5 Cayir koridoru
    float korYuk = (float)(EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK) / (float)KORIDOR_SAYISI;
    for (int k = 1; k <= KORIDOR_SAYISI; k++) {
        float ustY = (float)UST_BAR_YUKSEKLIK + (float)(k - 1) * korYuk;
        Color cimen = (k == oyun->oyuncuKoridor) ? (Color){ 88, 136, 62, 255 }
                    : (k % 2 == 0) ? (Color){ 72, 114, 52, 255 } : (Color){ 64, 104, 46, 255 };
        DrawRectangle(0, (int)ustY, OYUN_ALANI_GENISLIK, (int)korYuk + 1, cimen);
        DrawLine(0, (int)ustY, OYUN_ALANI_GENISLIK, (int)ustY, (Color){ 48, 82, 35, 255 });
        YaziCiz(f, TextFormat("K%d", k), OYUN_ALANI_GENISLIK - 36, (int)ustY + 8, 16, (Color){ 215, 228, 185, 145 });
    }

    // 3. Sol Tas Kale Duvari (Ana Us)
    int kx = (int)US_X, ky = UST_BAR_YUKSEKLIK + 6, kg = (int)US_GENISLIK;
    int kyuks = EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK - 12;
    DrawRectangle(kx, ky, kg, kyuks, (Color){ 108, 104, 98, 255 });
    for (int y = ky; y < ky + kyuks; y += 26) DrawLine(kx, y, kx + kg, y, (Color){ 68, 64, 58, 255 });
    for (int my = ky + 8; my < ky + kyuks - 24; my += 36) DrawRectangle(kx + kg - 4, my, 12, 22, (Color){ 128, 124, 116, 255 });
    DrawRectangle(kx + kg - 26, (int)KoridorMerkezY(3) - 34, 26, 68, (Color){ 78, 50, 30, 255 });
    DrawRectangleLinesEx((Rectangle){ (float)kx, (float)ky, (float)kg, (float)kyuks }, 2.5f, (Color){ 55, 52, 48, 255 });

    // 4. Arbaletli Asker (Oyuncu)
    float oy = KoridorMerkezY(oyun->oyuncuKoridor);
    if (oyun->gorsellerYuklendi) {
        Rectangle src = { 0, 0, (float)oyun->texAsker.width, (float)oyun->texAsker.height };
        DrawTexturePro(oyun->texAsker, src, (Rectangle){ OYUNCU_X - 38.0f, oy - 42.0f, 78.0f, 78.0f }, (Vector2){ 0, 0 }, 0.0f, WHITE);
    } else {
        DrawRectangle((int)OYUNCU_X - 22, (int)oy - 20, 42, 40, SKYBLUE);
    }

    // 5. Dusmanlar (dumdüz ilerler) ve sabit kirmizi hedef cercevesi
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        const Dusman *d = &oyun->dusmanlar[i];
        if (!d->aktif) continue;

        float boyut = (d->maxCan >= OGRE_CAN_ESIGI || d->hiz < OGRE_HIZ_ESIGI) ? 98.0f
                    : (d->hiz >= GOBLIN_HIZ_ESIGI) ? 76.0f : 82.0f;
        float sx = d->x - boyut * 0.5f, sy = d->y - boyut * 0.56f;

        if (oyun->gorsellerYuklendi) {
            Texture2D tex = DusmanGorseliSec(oyun, d);
            DrawTexturePro(tex, (Rectangle){ 0, 0, (float)tex.width, (float)tex.height },
                           (Rectangle){ sx, sy, boyut, boyut }, (Vector2){ 0, 0 }, 0.0f, WHITE);
        } else {
            DrawRectangle((int)d->x - 22, (int)d->y - 20, 44, 40, RED);
        }

        float barG = (d->maxCan >= OGRE_CAN_ESIGI) ? 58.0f : 44.0f;
        float bx = d->x - barG * 0.5f, by = sy - 8.0f;
        float oran = (float)d->can / (float)d->maxCan;
        DrawRectangle((int)bx, (int)by, (int)barG, 7, (Color){ 32, 22, 16, 230 });
        DrawRectangle((int)bx + 1, (int)by + 1, (int)((barG - 2) * oran), 5, (oran > 0.4f) ? GREEN : RED);
        YaziCiz(f, TextFormat("#%d", d->id), (int)bx - 24, (int)by - 4, 13, RENK_PARSOMEN);

        if (d->radarHedefiMi) {
            Rectangle cerceve = { sx + 2.0f, sy + 2.0f, boyut - 4.0f, boyut - 2.0f };
            DrawRectangleLinesEx(cerceve, 3.0f, (Color){ 225, 42, 34, 255 });
            DrawRectangle((int)d->x - 36, (int)(cerceve.y + cerceve.height + 2), 72, 18, (Color){ 145, 28, 22, 225 });
            YaziCiz(f, "HEDEF [T]", (int)d->x - 32, (int)(cerceve.y + cerceve.height + 3), 14, (Color){ 255, 232, 165, 255 });
        }
    }

    // 6. Arbalet Oklari
    for (int i = 0; i < MAX_MERMI; i++) {
        const Mermi *m = &oyun->mermiler[i];
        if (!m->aktif) continue;
        if (m->gudumluMu) {
            DrawLineEx((Vector2){ m->x - 16, m->y }, (Vector2){ m->x + 12, m->y }, 4.0f, GOLD);
            DrawCircle((int)m->x + 10, (int)m->y, 5.0f, ORANGE);
        } else {
            DrawLineEx((Vector2){ m->x - 12, m->y }, (Vector2){ m->x + 9, m->y }, 3.0f, (Color){ 120, 74, 38, 255 });
            DrawTriangle((Vector2){ m->x + 16, m->y }, (Vector2){ m->x + 7, m->y - 4 }, (Vector2){ m->x + 7, m->y + 4 }, LIGHTGRAY);
        }
    }

    RadarPaneliCiz(oyun);
    FiligranCiz(f);
}

static void OyunBittiEkraniCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;
    ClearBackground(RENK_MESE_KOYU);

    YaziCiz(f, oyun->kazandiMi ? "ZAFER! KALE BAŞARIYLA SAVUNULDU!" : "KALE DÜŞTÜ - SAVUNMA YARILDI!",
            120, 52, 36, oyun->kazandiMi ? (Color){ 168, 224, 98, 255 } : (Color){ 235, 86, 72, 255 });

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
// 8. ANA PROGRAM (main) - Pencere, tam ekran olcekleme ve oyun dongusu
// =========================================================================
int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(EKRAN_GENISLIK, EKRAN_YUKSEKLIK, "Kale Savunmasi - Orta Cag Fantezi (C & Raylib)");
    SetWindowMinSize(960, 560);
    SetTargetFPS(60);

    RenderTexture2D sanalEkran = LoadRenderTexture(EKRAN_GENISLIK, EKRAN_YUKSEKLIK);
    SetTextureFilter(sanalEkran.texture, TEXTURE_FILTER_BILINEAR);

    OyunVerisi oyun;
    KaynaklariYukle(&oyun);
    OyunuSifirla(&oyun);
    oyun.durum = DURUM_BASLIK;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (IsKeyPressed(KEY_F) || IsKeyPressed(KEY_F11)) ToggleBorderlessWindowed();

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
                if (IsKeyPressed(KEY_ENTER)) { OyunuSifirla(&oyun); oyun.durum = DURUM_OYNANIYOR; }
                if (IsKeyPressed(KEY_M))     { OyunuSifirla(&oyun); oyun.durum = DURUM_BASLIK; }
                break;
        }

        BeginTextureMode(sanalEkran);
        if (oyun.durum == DURUM_BASLIK) BaslikEkraniCiz(&oyun);
        else if (oyun.durum == DURUM_OYNANIYOR) OyunEkraniCiz(&oyun);
        else OyunBittiEkraniCiz(&oyun);
        EndTextureMode();

        BeginDrawing();
        ClearBackground(RENK_MESE_KOYU);
        float pG = (float)GetScreenWidth(), pY = (float)GetScreenHeight();
        float olcek = (pG / EKRAN_GENISLIK < pY / EKRAN_YUKSEKLIK) ? (pG / EKRAN_GENISLIK) : (pY / EKRAN_YUKSEKLIK);
        float hG = EKRAN_GENISLIK * olcek, hY = EKRAN_YUKSEKLIK * olcek;
        DrawTexturePro(sanalEkran.texture,
                       (Rectangle){ 0, 0, (float)sanalEkran.texture.width, -(float)sanalEkran.texture.height },
                       (Rectangle){ (pG - hG) * 0.5f, (pY - hY) * 0.5f, hG, hY },
                       (Vector2){ 0, 0 }, 0.0f, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(sanalEkran);
    KaynaklariTemizle(&oyun);
    CloseWindow();
    return 0;
}
