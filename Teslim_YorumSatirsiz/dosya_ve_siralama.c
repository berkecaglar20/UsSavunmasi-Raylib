#include "tipler.h"
#include <stdio.h>

bool SiralamaTakasGerekliMi(Dusman a, Dusman b, bool tehlikeyeGore) {
    if (tehlikeyeGore) {

        return (a.tehlikePuani < b.tehlikePuani);
    } else {

        return (a.x > b.x);
    }
}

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

int SkorlariOku(const char *dosyaAdi, SkorKaydi skorlar[], int maxSkor) {
    FILE *dosya = fopen(dosyaAdi, "r");
    if (dosya == NULL) {
        return 0;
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
