#include "tipler.h"
#include <math.h>
#include <stddef.h>

float KoridorMerkezY(int koridor) {
    float alanYuksekligi = (float)(EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK);
    float koridorYuksekligi = alanYuksekligi / (float)KORIDOR_SAYISI;
    return (float)UST_BAR_YUKSEKLIK + ((float)(koridor - 1) + 0.5f) * koridorYuksekligi;
}

int DusmanUsHasariHesapla(const Dusman *d) {
    if (d->hiz >= GOBLIN_HIZ_ESIGI) {
        return GOBLIN_US_HASARI;
    } else if (d->hiz < OGRE_HIZ_ESIGI || d->maxCan >= OGRE_CAN_ESIGI) {
        return OGRE_US_HASARI;
    } else {
        return ORK_US_HASARI;
    }
}

int TehlikePuaniHesapla(const Dusman *d) {

    float mesafe = d->x - (US_X + US_GENISLIK);
    if (mesafe < 0.0f) mesafe = 0.0f;

    int yakinlikPuani = (int)(OYUN_ALANI_GENISLIK - mesafe);
    int canPuani = d->can / 2;
    int hasarPuani = DusmanUsHasariHesapla(d) * 3;

    return yakinlikPuani + canPuani + hasarPuani;
}

int DusmanSkoruHesapla(const Dusman *d) {

    return DUSMAN_VURMA_SKORU + (d->maxCan / 2);
}

void HasarVer(Dusman *hedef, Mermi *m, int *toplamSkor) {

    if (hedef == NULL || m == NULL || toplamSkor == NULL) {
        return;
    }

    hedef->can -= m->hasar;
    m->aktif = false;

    if (hedef->can <= 0) {
        hedef->can = 0;
        hedef->aktif = false;
        hedef->radarHedefiMi = false;
        *toplamSkor += DusmanSkoruHesapla(hedef);
    }
}

void OyunuSifirla(OyunVerisi *oyun) {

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

    for (int i = 0; i < MAX_MERMI; i++) {
        oyun->mermiler[i].aktif = false;
        oyun->mermiler[i].gudumluMu = false;
        oyun->mermiler[i].hedefDusmanId = -1;
    }

    bool okundu = DalgalariOku(DALGA_DOSYASI, oyun->dusmanlar, &oyun->toplamDusmanSayisi);
    oyun->dalgaDosyaHatasi = !okundu;

    oyun->skorSayisi = SkorlariOku(SKOR_DOSYASI, oyun->skorlar, MAX_SKOR);
}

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

static void OzelRadarAtesiEt(OyunVerisi *oyun) {

    if (oyun->radarBekleme > 0.0f) {
        return;
    }

    Dusman siraliListe[MAX_DUSMAN];
    int aktifSayisi = 0;
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        if (oyun->dusmanlar[i].aktif) {
            siraliListe[aktifSayisi] = oyun->dusmanlar[i];
            aktifSayisi++;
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

static void RadarListesiniGuncelle(OyunVerisi *oyun) {
    oyun->radarListeSayisi = 0;

    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        oyun->dusmanlar[i].radarHedefiMi = false;

        if (oyun->dusmanlar[i].aktif) {
            oyun->dusmanlar[i].tehlikePuani = TehlikePuaniHesapla(&oyun->dusmanlar[i]);
            oyun->radarListesi[oyun->radarListeSayisi] = oyun->dusmanlar[i];
            oyun->radarListeSayisi++;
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

static Dusman *IdIleAktifDusmanBul(OyunVerisi *oyun, int hedefId) {
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        if (oyun->dusmanlar[i].aktif && oyun->dusmanlar[i].id == hedefId) {
            return &oyun->dusmanlar[i];
        }
    }
    return NULL;
}

void OyunuGuncelle(OyunVerisi *oyun, float dt) {

    oyun->gecenSure += dt;
    if (oyun->atesBekleme > 0.0f) oyun->atesBekleme -= dt;
    if (oyun->radarBekleme > 0.0f) oyun->radarBekleme -= dt;
    if (oyun->radarBekleme < 0.0f) oyun->radarBekleme = 0.0f;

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

    RadarListesiniGuncelle(oyun);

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
