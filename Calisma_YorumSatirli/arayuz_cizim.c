#include "tipler.h"
#include <math.h>  // sinf, atan2f, cosf (nabiz efekti ve gudumlu ok yonu icin)
#include <stdio.h>

// =========================================================================
// ORTA CAG FANTEZI RENK PALETI (Dogal, goz yormayan toprak/tas/parsomen tonlari)
// =========================================================================
#define RENK_MESE_KOYU    (Color){ 40, 27, 19, 255 }
#define RENK_MESE_ORTA    (Color){ 64, 43, 29, 255 }
#define RENK_MESE_ACIK    (Color){ 92, 62, 41, 255 }
#define RENK_PIRINC_ALTIN (Color){ 198, 160, 82, 255 }
#define RENK_PARSOMEN     (Color){ 232, 217, 184, 255 }
#define RENK_PARSOMEN_KOYU (Color){ 214, 195, 156, 255 }
#define RENK_MUREKKEP     (Color){ 48, 32, 22, 255 }
#define RENK_MUREKKEP_SILIK (Color){ 105, 82, 60, 255 }

// =========================================================================
// UST FONKSIYON 1: TURKCE KARAKTER DESTEKLI TTF FONT YUKLEME (LoadFontEx)
// Oyun dongusunden ONCE yalnizca 1 kez cagrilir (bellek yonetimi kurali).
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

// =========================================================================
// UST FONKSIYON 2: ORTA CAG SPRITE GORSELLERINI YUKLEME VE TEMIZLEME
// LoadTexture() oyun dongusunden ONCE 1 kez cagrilir; kapanista UnloadTexture().
// =========================================================================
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

// =========================================================================
// UST FONKSIYON 3: MERKEZI YAZI CIZME YARDIMCISI (DrawTextEx)
// =========================================================================
void YaziCiz(Font font, const char *metin, int x, int y, int boyut, Color renk) {
    Vector2 konum = { (float)x, (float)y };
    DrawTextEx(font, metin, konum, (float)boyut, 1.0f, renk);
}

// =========================================================================
// UST KURAL FONKSIYONLARI 4: DUSMAN TIPI, GORSELI VE RENGI SECIMI
// Savunmada hoca "yeni tur ekle" veya "rengini degistir" derse buradan yapilir.
// =========================================================================
Texture2D DusmanGorseliSec(const OyunVerisi *oyun, const Dusman *d) {
    if (d->maxCan >= OGRE_CAN_ESIGI || d->hiz < OGRE_HIZ_ESIGI) {
        return oyun->texOgre;   // Yavas & agir Gurzlu Ogre
    } else if (d->hiz >= GOBLIN_HIZ_ESIGI) {
        return oyun->texGoblin; // Hizli & cevik Hancerli Goblin
    } else {
        return oyun->texOrk;    // Dengeli Kilicli Ork Savasci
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
// YARDIMCI: MESE & PIRINC CERCEVELI AHŞAP PANEL CIZIMI
// =========================================================================
static void AhsapPanelCiz(int x, int y, int g, int yuks, Color icRenk) {
    DrawRectangle(x + 3, y + 3, g, yuks, (Color){ 15, 10, 8, 120 }); // Yumusak golge
    DrawRectangle(x, y, g, yuks, icRenk);
    DrawRectangleLinesEx((Rectangle){ (float)x, (float)y, (float)g, (float)yuks }, 3.0f, RENK_MESE_ACIK);
    DrawRectangleLinesEx((Rectangle){ (float)x + 3, (float)y + 3, (float)g - 6, (float)yuks - 6 }, 1.5f, RENK_PIRINC_ALTIN);

    // Dört koseye kucuk pirinc percin baslari
    DrawCircle(x + 9, y + 9, 2.5f, RENK_PIRINC_ALTIN);
    DrawCircle(x + g - 9, y + 9, 2.5f, RENK_PIRINC_ALTIN);
    DrawCircle(x + 9, y + yuks - 9, 2.5f, RENK_PIRINC_ALTIN);
    DrawCircle(x + g - 9, y + yuks - 9, 2.5f, RENK_PIRINC_ALTIN);
}

// =========================================================================
// ZORUNLU FILIGRAN: SAG UST KOSEDE SUREKLI GORUNUR EKIP TABELASI
// =========================================================================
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

// =========================================================================
// UST FONKSIYON 5: CAYIR CIMEN ARKA PLAN VE 5 KORIDOR PATIKASI CIZIMI
// rand() kullanilmaz; sabit matematiksel koordinatlarla ot tutami, cicek ve
// tas detaylari cizilir (her karede sabit ve titremesiz dogal gorunum).
// =========================================================================
static void CayirArkaPlanCiz(Font font, int aktifKoridor, float koridorYuksekligi, bool baslikModu) {
    for (int k = 1; k <= KORIDOR_SAYISI; k++) {
        float ustY = (float)UST_BAR_YUKSEKLIK + (float)(k - 1) * koridorYuksekligi;
        float ortaY = ustY + koridorYuksekligi * 0.5f;

        // 1. Dogal cayir yesili tonlari (aktif serit hafif gunes isigi alir)
        Color cimenRenk = (k % 2 == 0) ? (Color){ 72, 114, 52, 255 } : (Color){ 64, 104, 46, 255 };
        if (!baslikModu && k == aktifKoridor) {
            cimenRenk = (Color){ 88, 136, 62, 255 };
        }
        DrawRectangle(0, (int)ustY, OYUN_ALANI_GENISLIK, (int)koridorYuksekligi + 1, cimenRenk);

        // 2. Her koridorun ortasinda cignenmis hafif toprak yuruyus patikasi
        DrawRectangle((int)(US_X + US_GENISLIK), (int)(ortaY - 17),
                      OYUN_ALANI_GENISLIK - (int)(US_X + US_GENISLIK), 34,
                      (Color){ 104, 92, 62, 95 });
        DrawRectangle((int)(US_X + US_GENISLIK), (int)(ortaY - 8),
                      OYUN_ALANI_GENISLIK - (int)(US_X + US_GENISLIK), 16,
                      (Color){ 116, 102, 70, 75 });

        // 3. Koridorlar arasi koyu cim sinir cizgisi
        DrawLine(0, (int)ustY, OYUN_ALANI_GENISLIK, (int)ustY, (Color){ 48, 82, 35, 255 });

        // 4. Deterministik ot tutamlari, kir cicekleri ve kucuk cakil taslari
        for (int n = 0; n < 12; n++) {
            int gx = 135 + ((n * 67 + k * 41) % (OYUN_ALANI_GENISLIK - 165));
            int gyOffset = ((n * 29 + k * 17) % 2 == 0) ? -36 : 30;
            int gy = (int)ortaY + gyOffset;

            // Uc yaprakli cimen tutami
            Color otRenk = (n % 2 == 0) ? (Color){ 48, 84, 34, 255 } : (Color){ 102, 152, 68, 255 };
            DrawLine(gx, gy + 6, gx - 4, gy, otRenk);
            DrawLine(gx, gy + 6, gx, gy - 2, otRenk);
            DrawLine(gx, gy + 6, gx + 4, gy + 1, otRenk);

            // Bazi noktalarda kucuk kir cicegi (papatya / sari dugun cicegi)
            if ((n + k) % 3 == 0) {
                Color cicekRenk = ((n + k) % 2 == 0) ? (Color){ 242, 235, 200, 255 } : (Color){ 235, 196, 68, 255 };
                DrawCircle(gx + 14, gy - 4, 2.5f, cicekRenk);
                DrawCircle(gx + 14, gy - 4, 1.0f, (Color){ 170, 110, 40, 255 });
            }

            // Patika uzerinde minik cakil tasi
            if ((n + k) % 4 == 1) {
                DrawCircle(gx + 22, (int)ortaY + ((n % 3) - 1) * 7, 2.2f, (Color){ 135, 128, 114, 180 });
            }
        }

        // Koridor numarasi (tas tabela hissiyle sag kenarda)
        if (!baslikModu) {
            YaziCiz(font, TextFormat("K%d", k), OYUN_ALANI_GENISLIK - 36, (int)(ustY + 8), 16, (Color){ 215, 228, 185, 145 });
        }
    }
}

// =========================================================================
// UST FONKSIYON 6: ORTA CAG TAS KALE DUVARI (ANA US) CIZIMI
// Mazgalli siperler, tas tugla orgusu, ahsap kale kapisi, mesaleler ve
// us cani dustukce duvar uzerinde catlaklar gosterir.
// =========================================================================
static void KaleDuvariCiz(int usCani, float gecenSure) {
    int kx = (int)US_X;
    int ky = UST_BAR_YUKSEKLIK + 6;
    int kg = (int)US_GENISLIK;
    int kyuks = EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK - 12;

    // Kalenin dis golgesi
    DrawRectangle(kx + 4, ky + 4, kg + 6, kyuks, (Color){ 22, 34, 16, 130 });

    // Ana tas duvar govdesi
    DrawRectangle(kx, ky, kg, kyuks, (Color){ 108, 104, 98, 255 });

    // Yatay tas siralari ve harc cizgileri
    int siraYuk = 24;
    for (int y = ky; y < ky + kyuks; y += siraYuk) {
        int siraNo = (y - ky) / siraYuk;
        int yuk = (y + siraYuk > ky + kyuks) ? (ky + kyuks - y) : siraYuk;

        // Her siradaki taslarin tonu hafifce degisir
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

    // Sag kenarda mazgalli siperler (kale burc disleri)
    for (int my = ky + 8; my < ky + kyuks - 24; my += 36) {
        DrawRectangle(kx + kg - 4, my, 12, 22, (Color){ 128, 124, 116, 255 });
        DrawRectangleLines(kx + kg - 4, my, 12, 22, (Color){ 62, 58, 52, 255 });
    }

    // Ortada (3. koridor hizasi) demir takviyeli mese kale kapisi
    int kapiY = (int)KoridorMerkezY(3) - 34;
    DrawRectangle(kx + kg - 26, kapiY, 26, 68, (Color){ 78, 50, 30, 255 });
    DrawRectangleLines(kx + kg - 26, kapiY, 26, 68, (Color){ 38, 24, 14, 255 });
    DrawLine(kx + kg - 26, kapiY + 20, kx + kg, kapiY + 20, (Color){ 58, 58, 64, 255 });
    DrawLine(kx + kg - 26, kapiY + 48, kx + kg, kapiY + 48, (Color){ 58, 58, 64, 255 });

    // Ust ve alt burclarda titreyen duvar mesaleleri
    int mesaleYler[2] = { ky + 88, ky + kyuks - 92 };
    for (int i = 0; i < 2; i++) {
        int mx = kx + kg - 12;
        int my = mesaleYler[i];
        float titresim = sinf(gecenSure * 11.0f + (float)i * 2.0f) * 2.0f;

        DrawCircle(mx + 2, my, 16.0f + titresim, (Color){ 255, 160, 45, 45 }); // Sicak isik halesi
        DrawRectangle(mx - 2, my + 2, 4, 10, RENK_MESE_KOYU);
        DrawCircle(mx, my - 1, 5.5f + titresim * 0.3f, ORANGE);
        DrawCircle(mx, my - 2, 3.0f, YELLOW);
    }

    // Dis tas cerceve
    DrawRectangleLinesEx((Rectangle){ (float)kx, (float)ky, (float)kg, (float)kyuks }, 2.5f, (Color){ 55, 52, 48, 255 });

    // Kale cani dustukce duvar uzerinde hasar catlaklari belirir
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

// =========================================================================
// UST FONKSIYON 7: ARBALET OKU VE BUYULU GUDUMLU OK CIZIMI
// =========================================================================
static void ArbaletOkuCiz(const Mermi *m) {
    if (m->gudumluMu) {
        // Büyülü güdümlü ok (ates & altin izi)
        DrawCircle((int)(m->x - 6), (int)m->y, 11.0f, (Color){ 235, 95, 25, 90 });
        DrawLineEx((Vector2){ m->x - 16, m->y }, (Vector2){ m->x + 12, m->y }, 4.0f, GOLD);
        DrawCircle((int)(m->x + 10), (int)m->y, 5.0f, ORANGE);
        DrawCircle((int)(m->x + 11), (int)m->y, 2.5f, YELLOW);
    } else {
        // Standart Orta Cag arbalet oku (ahsap govde, beyaz tuy, celik uc)
        DrawLineEx((Vector2){ m->x - 12, m->y }, (Vector2){ m->x + 9, m->y }, 3.0f, (Color){ 120, 74, 38, 255 });
        // Arka tuy
        DrawLineEx((Vector2){ m->x - 14, m->y - 4 }, (Vector2){ m->x - 8, m->y }, 2.0f, RAYWHITE);
        DrawLineEx((Vector2){ m->x - 14, m->y + 4 }, (Vector2){ m->x - 8, m->y }, 2.0f, RAYWHITE);
        // Celik ok ucu
        DrawTriangle((Vector2){ m->x + 16, m->y },
                     (Vector2){ m->x + 7, m->y - 4 },
                     (Vector2){ m->x + 7, m->y + 4 },
                     (Color){ 210, 218, 226, 255 });
    }
}

// =========================================================================
// YARDIMCI: PARSOMEN KALE SEREF DEFTERI (YUKSEK SKOR TABLOSU)
// =========================================================================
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

// =========================================================================
// DURUM 1: BASLIK (ACILIS) EKRANI - ORTA CAG KALE & CAYIR ATMOSFERI
// =========================================================================
void BaslikEkraniCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;

    // Arka planda canli cayir ve kale duvarini goster
    float alanYuk = (float)(EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK);
    float korYuk = alanYuk / (float)KORIDOR_SAYISI;
    DrawRectangle(0, 0, EKRAN_GENISLIK, UST_BAR_YUKSEKLIK, RENK_MESE_KOYU);
    CayirArkaPlanCiz(f, 3, korYuk, true);
    DrawRectangle(OYUN_ALANI_GENISLIK, UST_BAR_YUKSEKLIK, RADAR_PANEL_GENISLIK, (int)alanYuk, (Color){ 58, 94, 42, 255 });
    KaleDuvariCiz(BASLANGIC_US_CANI, 0.0f);

    // Arka plani yumusak karartarak on plandaki parsomen panelleri one cikar
    DrawRectangle(0, 0, EKRAN_GENISLIK, EKRAN_YUKSEKLIK, (Color){ 18, 14, 10, 145 });

    // Baslik bandi
    YaziCiz(f, "KALE SAVUNMASI: GÖLGELERE KARŞI", 105, 30, 40, RENK_PIRINC_ALTIN);
    YaziCiz(f, "Orta Çağ Fantezi Strateji & Aksiyon (C & Raylib)", 105, 78, 21, RENK_PARSOMEN);

    // Sol Panel: Savas Rehberi & Birlik Tanitimi (Gercek Sprite'larla!)
    AhsapPanelCiz(105, 130, 485, 380, RENK_PARSOMEN);
    YaziCiz(f, "SAVUNMA REHBERİ", 252, 144, 22, RENK_MUREKKEP);
    DrawLine(125, 174, 570, 174, RENK_MUREKKEP_SILIK);

    YaziCiz(f, "W / S veya Yukarı / Aşağı : Burç Şeridi Değiştir", 125, 184, 17, RENK_MUREKKEP);
    YaziCiz(f, "SPACE : Arbalet Oku Ateşle", 125, 209, 17, RENK_MUREKKEP);
    YaziCiz(f, "T : Büyülü Güdümlü Ok (5 sn Cooldown)", 125, 234, 17, (Color){ 158, 52, 22, 255 });
    YaziCiz(f, "TAB : Ham (Sırasız) / Bubble Sort (Sıralı)", 125, 259, 17, (Color){ 32, 102, 52, 255 });
    YaziCiz(f, "K : Sıralama Kriteri (Tehlike / Mesafe)", 125, 284, 17, RENK_MUREKKEP);
    YaziCiz(f, "F / F11 : Tam Ekran Aç / Kapat", 125, 309, 17, (Color){ 88, 56, 28, 255 });

    // Birlik onizleme seridi (4 gercek piksel-art karakteri gosterir)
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

    // Sag Panel: Kalici Yuksek Skor Defteri
    YuksekSkorTablosuCiz(oyun, 620, 130, 470);

    // Baslatma cagrisi
    if (oyun->dalgaDosyaHatasi) {
        AhsapPanelCiz(210, 545, 780, 58, (Color){ 115, 28, 24, 245 });
        YaziCiz(f, "HATA: dalgalar.txt bulunamadı! Exe ile aynı klasöre koyun.", 245, 562, 22, WHITE);
    } else {
        AhsapPanelCiz(330, 545, 540, 62, RENK_MESE_ORTA);
        YaziCiz(f, "SAVUNMAYA BAŞLA  [ENTER]", 405, 562, 28, RENK_PIRINC_ALTIN);
    }

    FiligranCiz(f);
}

// =========================================================================
// YARDIMCI: SAGDAKI PARSOMEN AKILLI RADAR VE BUBBLE SORT PANELI
// =========================================================================
static void RadarPaneliCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;
    int px = OYUN_ALANI_GENISLIK;
    int py = UST_BAR_YUKSEKLIK;
    int pw = RADAR_PANEL_GENISLIK;
    int ph = EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK;

    // Koyu mese dis cerceve + iceride eskitilmis parsomen kagidi
    DrawRectangle(px, py, pw, ph, RENK_MESE_KOYU);
    DrawRectangle(px + 8, py + 8, pw - 16, ph - 16, RENK_PARSOMEN);
    DrawRectangleLinesEx((Rectangle){ (float)px + 8, (float)py + 8, (float)pw - 16, (float)ph - 16 }, 2.0f, RENK_MESE_ACIK);
    DrawLine(px, py, px, EKRAN_YUKSEKLIK, RENK_PIRINC_ALTIN);

    // Baslik
    YaziCiz(f, "GÖZCÜ PARŞÖMENİ", px + 56, py + 16, 21, RENK_MUREKKEP);

    // TAB ile gecilen Bubble Sort / Ham Liste durumu banner'i
    Color modRenk = oyun->radarSiraliMod ? (Color){ 42, 108, 52, 255 } : (Color){ 156, 86, 28, 255 };
    DrawRectangle(px + 16, py + 46, pw - 32, 30, modRenk);
    DrawRectangleLines(px + 16, py + 46, pw - 32, 30, RENK_MESE_KOYU);
    YaziCiz(f, oyun->radarSiraliMod ? "MOD: BUBBLE SORT (SIRALI)" : "MOD: HAM LİSTE (SIRASIZ)",
            px + 34, py + 52, 17, WHITE);

    // Kriter ve kontrol ipucu
    YaziCiz(f, oyun->tehlikeyeGoreSirala ? "Kriter [K]: Tehlike Puanı (Azalan)" : "Kriter [K]: Kaleye Mesafe (Artan)",
            px + 18, py + 84, 15, RENK_MUREKKEP);
    YaziCiz(f, "[TAB]: Sırasız / Sıralı Geçiş", px + 18, py + 104, 15, (Color){ 135, 62, 22, 255 });

    // Tablo sutun basliklari
    int tabloY = py + 132;
    DrawLine(px + 16, tabloY - 5, px + pw - 16, tabloY - 5, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "ID", px + 18, tabloY, 15, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "TÜR", px + 54, tabloY, 15, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "KOR", px + 114, tabloY, 15, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "X", px + 158, tabloY, 15, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "CAN", px + 202, tabloY, 15, RENK_MUREKKEP_SILIK);
    YaziCiz(f, "PUAN", px + 252, tabloY, 15, RENK_MUREKKEP_SILIK);
    DrawLine(px + 16, tabloY + 21, px + pw - 16, tabloY + 21, RENK_MUREKKEP_SILIK);

    // Ekrandaki aktif dusman satirlari
    int satirSayisi = oyun->radarListeSayisi < 13 ? oyun->radarListeSayisi : 13;
    for (int i = 0; i < satirSayisi; i++) {
        const Dusman *d = &oyun->radarListesi[i];
        int sy = tabloY + 28 + i * 28;

        // Bubble Sort aktifse 1. siradaki hedefi kirmizi balmumu tonuyla vurgula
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

    // Alt kisimda [T] Buyulu Gudumlu Ok Cooldown Bari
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

// =========================================================================
// DURUM 2: AKTIF OYUN EKRANI (KALE, CAYIR, ARBALETCI, GOBLIN/ORK/OGRE)
// =========================================================================
void OyunEkraniCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;
    ClearBackground(RENK_MESE_KOYU);

    // --- 1. UST BILGI CUBUGU (KOYU MESE VE PIRINC HUD) ---
    DrawRectangle(0, 0, EKRAN_GENISLIK, UST_BAR_YUKSEKLIK, RENK_MESE_KOYU);
    DrawRectangle(0, UST_BAR_YUKSEKLIK - 3, EKRAN_GENISLIK, 3, RENK_PIRINC_ALTIN);

    YaziCiz(f, TextFormat("DALGA: %d", oyun->ulasilanDalga), 18, 26, 23, RENK_PIRINC_ALTIN);
    YaziCiz(f, TextFormat("SÜRE: %.1f sn", oyun->gecenSure), 150, 27, 21, RENK_PARSOMEN);
    YaziCiz(f, TextFormat("SKOR: %d", oyun->toplamSkor), 315, 26, 23, GOLD);
    YaziCiz(f, TextFormat("VURULAN: %d/%d", oyun->vurulanDusman, oyun->toplamDusmanSayisi), 460, 28, 19, (Color){ 158, 218, 118, 255 });

    // Kale Dayaniklilik Bari
    YaziCiz(f, "KALE:", 625, 27, 20, RENK_PARSOMEN);
    int barX = 690, barY = 25, barG = 192, barYuks = 26;
    float canOrani = (float)oyun->usCani / (float)BASLANGIC_US_CANI;
    DrawRectangle(barX, barY, barG, barYuks, (Color){ 52, 22, 18, 255 });
    DrawRectangle(barX, barY, (int)(barG * canOrani), barYuks,
                  (canOrani > 0.35f) ? (Color){ 72, 158, 62, 255 } : (Color){ 185, 45, 38, 255 });
    DrawRectangleLinesEx((Rectangle){ (float)barX, (float)barY, (float)barG, (float)barYuks }, 2.0f, RENK_PIRINC_ALTIN);
    YaziCiz(f, TextFormat("%d%%", oyun->usCani), barX + 76, barY + 3, 19, WHITE);

    // --- 2. CAYIR CIMEN ARKA PLAN VE 5 KORIDOR ---
    float alanYuksekligi = (float)(EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK);
    float koridorYuksekligi = alanYuksekligi / (float)KORIDOR_SAYISI;
    CayirArkaPlanCiz(f, oyun->oyuncuKoridor, koridorYuksekligi, false);

    // --- 3. SOL TARAFTAKI ORTA CAG TAS KALE DUVARI (ANA US) ---
    KaleDuvariCiz(oyun->usCani, oyun->gecenSure);

    // --- 4. ARBALETLI ASKER (OYUNCU) ---
    float oy = KoridorMerkezY(oyun->oyuncuKoridor);
    DrawEllipse((int)OYUNCU_X, (int)(oy + 30), 26.0f, 9.0f, (Color){ 20, 32, 14, 115 });

    if (oyun->gorsellerYuklendi) {
        Rectangle src = { 0, 0, (float)oyun->texAsker.width, (float)oyun->texAsker.height };
        Rectangle dst = { OYUNCU_X - 38.0f, oy - 42.0f, 78.0f, 78.0f };
        DrawTexturePro(oyun->texAsker, src, dst, (Vector2){ 0, 0 }, 0.0f, WHITE);
    } else {
        DrawRectangle((int)(OYUNCU_X - 22), (int)(oy - 20), 42, 40, (Color){ 55, 105, 165, 255 });
    }

    // --- 5. AKTIF DUSMANLAR (GOBLIN / ORK / OGRE) VE HEDEF CERCEVESI ---
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        const Dusman *d = &oyun->dusmanlar[i];
        if (!d->aktif) continue;

        // Dusman turune gore boyut hiyerarsisi (her arkadasin yuzu/gozlugu net gorunur)
        float boyut = 82.0f;
        if (d->maxCan >= OGRE_CAN_ESIGI || d->hiz < OGRE_HIZ_ESIGI) boyut = 98.0f;
        else if (d->hiz >= GOBLIN_HIZ_ESIGI) boyut = 76.0f;

        // Hafif yurume salinimi (canli animasyon hissi)
        float adimSalinim = sinf(oyun->gecenSure * (d->hiz * 0.12f) + (float)d->id) * 2.5f;
        float spriteX = d->x - boyut * 0.5f;
        float spriteY = d->y - boyut * 0.56f + adimSalinim;

        // Zemin golgesi
        DrawEllipse((int)d->x, (int)(d->y + boyut * 0.34f), boyut * 0.34f, 8.0f, (Color){ 18, 28, 12, 120 });

        if (oyun->gorsellerYuklendi) {
            Texture2D tex = DusmanGorseliSec(oyun, d);
            Rectangle src = { 0, 0, (float)tex.width, (float)tex.height };
            Rectangle dst = { spriteX, spriteY, boyut, boyut };
            DrawTexturePro(tex, src, dst, (Vector2){ 0, 0 }, 0.0f, WHITE);
        } else {
            DrawRectangle((int)(d->x - 22), (int)(d->y - 20), 44, 40, DusmanRengiSec(d));
        }

        // Dusman ustu can bari + ID etiketi (ahsap cerceveli)
        float barG2 = (d->maxCan >= OGRE_CAN_ESIGI) ? 58.0f : 44.0f;
        float barX2 = d->x - barG2 * 0.5f;
        float barY2 = spriteY - 8.0f;
        float dCanOrani = (float)d->can / (float)d->maxCan;

        DrawRectangle((int)barX2, (int)barY2, (int)barG2, 7, (Color){ 32, 22, 16, 230 });
        DrawRectangle((int)barX2 + 1, (int)barY2 + 1, (int)((barG2 - 2) * dCanOrani), 5,
                      (dCanOrani > 0.4f) ? (Color){ 95, 198, 68, 255 } : (Color){ 215, 58, 42, 255 });
        DrawRectangleLines((int)barX2, (int)barY2, (int)barG2, 7, RENK_MESE_ACIK);
        YaziCiz(f, TextFormat("#%d", d->id), (int)(barX2 - 24), (int)(barY2 - 4), 13, RENK_PARSOMEN);

        // Bubble Sort 1. siradaki hedefse (radarHedefiMi == true) KIRMIZI HEDEF CERCEVESI!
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

    // --- 6. MERMILER (ARBALET OKU VE BUYULU GUDUMLU OK) ---
    for (int i = 0; i < MAX_MERMI; i++) {
        const Mermi *m = &oyun->mermiler[i];
        if (!m->aktif) continue;
        ArbaletOkuCiz(m);
    }

    // --- 7. SAGDAKI PARSOMEN RADAR PANELI VE ZORUNLU FILIGRAN ---
    RadarPaneliCiz(oyun);
    FiligranCiz(f);
}

// =========================================================================
// DURUM 3: OYUN BITTI (ZAFER / KALE DUSTU) EKRANI
// =========================================================================
void OyunBittiEkraniCiz(const OyunVerisi *oyun) {
    Font f = oyun->oyunFontu;

    float alanYuk = (float)(EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK);
    float korYuk = alanYuk / (float)KORIDOR_SAYISI;
    DrawRectangle(0, 0, EKRAN_GENISLIK, UST_BAR_YUKSEKLIK, RENK_MESE_KOYU);
    CayirArkaPlanCiz(f, 3, korYuk, true);
    DrawRectangle(OYUN_ALANI_GENISLIK, UST_BAR_YUKSEKLIK, RADAR_PANEL_GENISLIK, (int)alanYuk, (Color){ 58, 94, 42, 255 });
    KaleDuvariCiz(oyun->usCani, 0.0f);
    DrawRectangle(0, 0, EKRAN_GENISLIK, EKRAN_YUKSEKLIK, (Color){ 16, 12, 9, 175 });

    // Zafer veya yenilgi basligi (Sag ustteki filigranla cakismaz)
    if (oyun->kazandiMi) {
        YaziCiz(f, "ZAFER! KALE BAŞARIYLA SAVUNULDU!", 120, 52, 36, (Color){ 168, 224, 98, 255 });
    } else {
        YaziCiz(f, "KALE DÜŞTÜ - SAVUNMA YARILDI!", 120, 52, 38, (Color){ 235, 86, 72, 255 });
    }

    // Sol parsomen: Savas Raporu
    AhsapPanelCiz(120, 145, 445, 255, RENK_PARSOMEN);
    YaziCiz(f, "SAVAŞ RAPORU", 258, 165, 24, RENK_MUREKKEP);
    DrawLine(142, 198, 542, 198, RENK_MUREKKEP_SILIK);

    YaziCiz(f, TextFormat("Ulaşılan Dalga : %d", oyun->ulasilanDalga), 155, 218, 23, RENK_MUREKKEP);
    YaziCiz(f, TextFormat("Vurulan Düşman : %d / %d", oyun->vurulanDusman, oyun->toplamDusmanSayisi), 155, 258, 23, RENK_MUREKKEP);
    YaziCiz(f, TextFormat("Toplam Skor : %d", oyun->toplamSkor), 155, 298, 25, (Color){ 142, 42, 24, 255 });
    YaziCiz(f, "Skor savunma_skorlari.txt dosyasına kaydedildi.", 145, 358, 16, RENK_MUREKKEP_SILIK);

    // Sag parsomen: Kalici Seref Defteri
    YuksekSkorTablosuCiz(oyun, 600, 145, 470);

    // Alt yonerge bandi
    AhsapPanelCiz(250, 470, 700, 60, RENK_MESE_ORTA);
    YaziCiz(f, "[ENTER] Tekrar Savun   |   [M] Ana Menü   |   [ESC] Çıkış", 292, 487, 23, RENK_PIRINC_ALTIN);

    FiligranCiz(f);
}
