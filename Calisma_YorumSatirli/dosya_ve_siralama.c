#include "tipler.h"
#include <stdio.h> // fopen, fscanf, fprintf, fclose fonksiyonlari icin

// =========================================================================
// UST KURAL FONKSIYONU (SAVUNMADA DEGISEBILECEK KISIM)
// Bubble Sort sirasinda iki dusmanin yer degistirip degistirmeyecegine karar verir.
// Hoca "buyukten kucuge degil kucukten buyuge sirala" derse sadece '<' veya '>'
// isaretini bu fonksiyonda degistirmen yeterlidir!
// =========================================================================
bool SiralamaTakasGerekliMi(Dusman a, Dusman b, bool tehlikeyeGore) {
    if (tehlikeyeGore) {
        // Tehlike puanina gore BUYUKTEN KUCUGE sirala (en tehlikeli 1. sirada)
        return (a.tehlikePuani < b.tehlikePuani);
    } else {
        // Usse olan X mesafesine gore KUCUKTEN BUYUGE sirala (en yakin 1. sirada)
        return (a.x > b.x);
    }
}

// =========================================================================
// BUBBLE SORT 1: AKTIF DUSMANLARI SIRALA (OYUN ICI AKILLI RADAR)
// Komsu elemanlari karsilastirarak en oncelikli hedefi dizinin 0. indeksine tasir.
// =========================================================================
void DusmanlariBubbleSortSirala(Dusman liste[], int elemanSayisi, bool tehlikeyeGore) {
    // Dis dongu: Kac tur siralama yapilacagini belirler
    for (int i = 0; i < elemanSayisi - 1; i++) {
        // Ic dongu: Yan yana duran elemanlari (j ve j+1) karsilastirir
        for (int j = 0; j < elemanSayisi - 1 - i; j++) {
            // Ust kural fonksiyonu true donerse iki dusmani yer degistir (swap)
            if (SiralamaTakasGerekliMi(liste[j], liste[j + 1], tehlikeyeGore)) {
                Dusman gecici = liste[j];
                liste[j] = liste[j + 1];
                liste[j + 1] = gecici;
            }
        }
    }
}

// =========================================================================
// BUBBLE SORT 2: YUKSEK SKOR TABLOSUNU SIRALA (BUYUKTEN KUCUGE)
// En yuksek skoru listenin basina (0. indekse) yerlestirir.
// =========================================================================
void SkorlariBubbleSortSirala(SkorKaydi skorlar[], int elemanSayisi) {
    for (int i = 0; i < elemanSayisi - 1; i++) {
        for (int j = 0; j < elemanSayisi - 1 - i; j++) {
            // Soldaki skor sagdakinden kucukse yer degistir (buyukten kucuge siralama)
            if (skorlar[j].skor < skorlar[j + 1].skor) {
                SkorKaydi gecici = skorlar[j];
                skorlar[j] = skorlar[j + 1];
                skorlar[j + 1] = gecici;
            }
        }
    }
}

// =========================================================================
// HARICI DOSYADAN OKUMA: dalgalar.txt (ZORUNLU)
// Satir formati: DalgaNo CikisSaniyesi Koridor Can Hiz
// Ornek satir  : 1 2.0 1 100 80.0
// Rastgele dusman uretilmez; tum veriler bu dosyadan okunur.
// =========================================================================
bool DalgalariOku(const char *dosyaAdi, Dusman dusmanlar[], int *toplamDusman) {
    FILE *dosya = fopen(dosyaAdi, "r"); // Dosyayi okuma ("r") modunda ac
    *toplamDusman = 0;

    // Dosya acilamazsa false donerek ana programa haber ver
    if (dosya == NULL) {
        return false;
    }

    int dalgaNo, koridor, can;
    float cikisSaniyesi, hiz;

    // Dosya sonuna kadar ve MAX_DUSMAN kapasitesi dolana kadar satir satir oku
    while (*toplamDusman < MAX_DUSMAN &&
           fscanf(dosya, "%d %f %d %d %f", &dalgaNo, &cikisSaniyesi, &koridor, &can, &hiz) == 5) {

        // Koridor 1..5 disindaysa guvenli araliga cek (hatali .txt duzenlemesine karsi)
        if (koridor < 1) koridor = 1;
        if (koridor > KORIDOR_SAYISI) koridor = KORIDOR_SAYISI;

        // Can veya hiz 0/negatif girildiyse minimum guvenli deger ata
        if (can < 10) can = 10;
        if (hiz < 10.0f) hiz = 10.0f;

        // Yeni dusman kaydini dizideki siradaki indekse yerlestir
        int idx = *toplamDusman;
        dusmanlar[idx].id = idx + 1;
        dusmanlar[idx].dalgaNo = dalgaNo;
        dusmanlar[idx].cikisSaniyesi = cikisSaniyesi;
        dusmanlar[idx].koridor = koridor;
        dusmanlar[idx].can = can;
        dusmanlar[idx].maxCan = can;
        dusmanlar[idx].hiz = hiz * DUSMAN_HIZ_CARPANI;

        // Baslangic konumu: Savas alaninin sag kenarinin hemen disi
        dusmanlar[idx].x = (float)OYUN_ALANI_GENISLIK - 20.0f;
        dusmanlar[idx].y = KoridorMerkezY(koridor);

        dusmanlar[idx].tehlikePuani = 0;
        dusmanlar[idx].aktif = false;         // Cikis saniyesi gelince true olacak
        dusmanlar[idx].radarHedefiMi = false;
        dusmanlar[idx].dogduMu = false;

        (*toplamDusman)++; // Okunan dusman sayisini 1 artir (pointer ile)
    }

    fclose(dosya); // Dosyayi kapat (bellek sizintisini onler)
    return (*toplamDusman > 0);
}

// =========================================================================
// KALICILIK (OKUMA): savunma_skorlari.txt
// Oyun acildiginda daha once kaydedilmis yuksek skorlari okur ve siralar.
// Satir formati: Dalga Vurulan Skor
// =========================================================================
int SkorlariOku(const char *dosyaAdi, SkorKaydi skorlar[], int maxSkor) {
    FILE *dosya = fopen(dosyaAdi, "r");
    if (dosya == NULL) {
        return 0; // Dosya henuz yoksa 0 kayitla basla (hata degil)
    }

    int sayac = 0;
    while (sayac < maxSkor &&
           fscanf(dosya, "%d %d %d", &skorlar[sayac].dalga,
                  &skorlar[sayac].vurulan, &skorlar[sayac].skor) == 3) {
        sayac++;
    }

    fclose(dosya);

    // Okunan skorlari Bubble Sort ile buyukten kucuge sirala
    SkorlariBubbleSortSirala(skorlar, sayac);
    return sayac;
}

// =========================================================================
// KALICILIK (YAZMA): savunma_skorlari.txt
// Sirali yuksek skor listesini dosyaya kalici olarak yazar.
// =========================================================================
void SkorlariYaz(const char *dosyaAdi, const SkorKaydi skorlar[], int skorSayisi) {
    FILE *dosya = fopen(dosyaAdi, "w"); // Dosyayi yazma ("w") modunda ac
    if (dosya == NULL) {
        return;
    }

    // Her skor kaydini ayri bir satir olarak yaz
    for (int i = 0; i < skorSayisi; i++) {
        fprintf(dosya, "%d %d %d\n", skorlar[i].dalga, skorlar[i].vurulan, skorlar[i].skor);
    }

    fclose(dosya);
}

// =========================================================================
// OYUN BITINCE YENI SKORU EKLE, SIRALA VE DOSYAYA KAYDET
// =========================================================================
void YeniSkoruKaydet(OyunVerisi *oyun) {
    // Ayni oyun icin skoru birden fazla kez yazmamak icin kontrol et
    if (oyun->skorKaydedildiMi) {
        return;
    }

    // Yeni kaydi hazirla
    SkorKaydi yeni;
    yeni.dalga = oyun->ulasilanDalga;
    yeni.vurulan = oyun->vurulanDusman;
    yeni.skor = oyun->toplamSkor;

    // Dizi dolu degilse sona ekle; doluysa en dusuk skordan buyukse degistir
    if (oyun->skorSayisi < MAX_SKOR) {
        oyun->skorlar[oyun->skorSayisi] = yeni;
        oyun->skorSayisi++;
    } else if (yeni.skor > oyun->skorlar[MAX_SKOR - 1].skor) {
        oyun->skorlar[MAX_SKOR - 1] = yeni;
    }

    // Tum skorlari Bubble Sort ile yeniden sirala ve dosyaya yaz
    SkorlariBubbleSortSirala(oyun->skorlar, oyun->skorSayisi);
    SkorlariYaz(SKOR_DOSYASI, oyun->skorlar, oyun->skorSayisi);
    oyun->skorKaydedildiMi = true;
}
