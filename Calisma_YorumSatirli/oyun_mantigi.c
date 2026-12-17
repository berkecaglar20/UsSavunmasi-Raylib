#include "tipler.h"
#include <math.h>   // sqrtf fonksiyonu icin (gudumlu mermi yon hesabi)
#include <stddef.h> // NULL icin

// =========================================================================
// UST KURAL FONKSIYONU 1: KORIDOR MERKEZ Y KOORDINATI
// 1..5 arasi koridor numarasini ekrandaki Y piksel merkezine cevirir.
// =========================================================================
float KoridorMerkezY(int koridor) {
    float alanYuksekligi = (float)(EKRAN_YUKSEKLIK - UST_BAR_YUKSEKLIK);
    float koridorYuksekligi = alanYuksekligi / (float)KORIDOR_SAYISI;
    return (float)UST_BAR_YUKSEKLIK + ((float)(koridor - 1) + 0.5f) * koridorYuksekligi;
}

// =========================================================================
// UST KURAL FONKSIYONU 2: DUSMANIN SALDIRI HIZINA GORE KALE HASARI
// Hizli dusmanlar (Goblin) az hasar, orta dusmanlar (Ork) orta hasar,
// yavas ama agir dusmanlar (Ogre) en yuksek hasari verir.
// =========================================================================
int DusmanUsHasariHesapla(const Dusman *d) {
    if (d->hiz >= GOBLIN_HIZ_ESIGI) {
        return GOBLIN_US_HASARI; // Hizli Goblin -> 10 hasar
    } else if (d->hiz < OGRE_HIZ_ESIGI || d->maxCan >= OGRE_CAN_ESIGI) {
        return OGRE_US_HASARI;   // Yavas Agir Ogre -> 35 hasar
    } else {
        return ORK_US_HASARI;    // Orta Hizli Ork -> 20 hasar
    }
}

// =========================================================================
// UST KURAL FONKSIYONU 3: TEHLIKE PUANI FORMULU (SAVUNMADA KOLAY DEGISIR)
// Bir dusman kaleye ne kadar yakinsa, cani ve kale hasari ne kadar yuksekse
// tehlike puani o kadar artar. Bubble Sort en kritik hedefi en basa alir.
// =========================================================================
int TehlikePuaniHesapla(const Dusman *d) {
    // Kaleye yaklastikca yakinlikPuani artar (0 ile ~800 arasi)
    float mesafe = d->x - (US_X + US_GENISLIK);
    if (mesafe < 0.0f) mesafe = 0.0f;

    int yakinlikPuani = (int)(OYUN_ALANI_GENISLIK - mesafe);
    int canPuani = d->can / 2;
    int hasarPuani = DusmanUsHasariHesapla(d) * 3;

    return yakinlikPuani + canPuani + hasarPuani;
}

// =========================================================================
// UST KURAL FONKSIYONU 3: DUSMAN YOK EDILINCE KAZANILAN SKOR
// Savunmada "hizli dusman daha fazla puan versin" gibi istek gelirse
// sadece bu kucuk fonksiyonu degistirmek yeterlidir.
// =========================================================================
int DusmanSkoruHesapla(const Dusman *d) {
    // Temel skor + dusmanin baslangic caninin yarisi kadar bonus
    return DUSMAN_VURMA_SKORU + (d->maxCan / 2);
}

// =========================================================================
// ZORUNLU ISARETCI (POINTER) FONKSIYONU - FOYDEKI TAM IMZA
// Mermi dusmana carptiginda cagrilir:
//   - hedef->can degerini m->hasar kadar azaltir
//   - m->aktif degerini false yapar (mermi tukenir)
//   - Dusmanin cani 0 veya altina duserse dusmani pasif yapar ve *toplamSkor'u artirir
// =========================================================================
void HasarVer(Dusman *hedef, Mermi *m, int *toplamSkor) {
    // Guvenlik kontrolu: pointerlardan biri NULL ise islem yapma
    if (hedef == NULL || m == NULL || toplamSkor == NULL) {
        return;
    }

    hedef->can -= m->hasar; // Pointer uzerinden dusmanin canini azalt
    m->aktif = false;       // Carpan mermiyi pasif hale getir

    // Dusmanin cani bittiyse yok et ve skoru pointer uzerinden artir
    if (hedef->can <= 0) {
        hedef->can = 0;
        hedef->aktif = false;
        hedef->radarHedefiMi = false;
        *toplamSkor += DusmanSkoruHesapla(hedef);
    }
}

// =========================================================================
// OYUNU SIFIRLA VE dalgalar.txt DOSYASINDAN YENIDEN YUKLE
// =========================================================================
void OyunuSifirla(OyunVerisi *oyun) {
    // Temel oyun degiskenlerini baslangic degerlerine cek
    oyun->oyuncuKoridor = 3; // Ortadaki 3. koridordan basla
    oyun->usCani = BASLANGIC_US_CANI;
    oyun->toplamSkor = 0;
    oyun->vurulanDusman = 0;
    oyun->ulasilanDalga = 1;
    oyun->gecenSure = 0.0f;
    oyun->atesBekleme = 0.0f;
    oyun->radarBekleme = 0.0f; // Oyun basinda T (Akilli Radar) hazir olsun
    oyun->radarListeSayisi = 0;
    oyun->radarSiraliMod = true;      // Varsayilan olarak Bubble Sort sirali gosterim
    oyun->tehlikeyeGoreSirala = true; // Varsayilan olarak Tehlike Puanina gore sirala
    oyun->kazandiMi = false;
    oyun->skorKaydedildiMi = false;

    // Tum mermileri temizle (pasif yap)
    for (int i = 0; i < MAX_MERMI; i++) {
        oyun->mermiler[i].aktif = false;
        oyun->mermiler[i].gudumluMu = false;
        oyun->mermiler[i].hedefDusmanId = -1;
    }

    // Dusman dalgalarini dalgalar.txt dosyasindan oku
    bool okundu = DalgalariOku(DALGA_DOSYASI, oyun->dusmanlar, &oyun->toplamDusmanSayisi);
    oyun->dalgaDosyaHatasi = !okundu;

    // Kalici skor tablosunu savunma_skorlari.txt dosyasindan yukle
    oyun->skorSayisi = SkorlariOku(SKOR_DOSYASI, oyun->skorlar, MAX_SKOR);
}

// =========================================================================
// YARDIMCI: BOS MERMI YUVASI BUL VE STANDART MERMI ATESLE (SPACE)
// =========================================================================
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
            break; // Tek mermi olusturup donguden cik
        }
    }
}

// =========================================================================
// YARDIMCI: AKILLI RADAR / OZEL GUDUMLU MERMI ATESLE (T TUSU)
// Bubble Sort ile bulunan 1. siradaki (en tehlikeli/yakin) dusmana kilitlenir.
// 5 saniyelik bekleme suresi (cooldown) uygular.
// =========================================================================
static void OzelRadarAtesiEt(OyunVerisi *oyun) {
    // Bekleme suresi dolmadiysa veya sahnede aktif dusman yoksa atesleme
    if (oyun->radarBekleme > 0.0f) {
        return;
    }

    // Aktif dusmanlari gecici diziye topla ve kesin olarak Bubble Sort ile sirala
    Dusman siraliListe[MAX_DUSMAN];
    int aktifSayisi = 0;
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        if (oyun->dusmanlar[i].aktif) {
            siraliListe[aktifSayisi] = oyun->dusmanlar[i];
            aktifSayisi++;
        }
    }

    if (aktifSayisi == 0) {
        return; // Ekranda hedef yok
    }

    // En tehlikeli/yakin hedefi bulmak icin Bubble Sort calistir
    DusmanlariBubbleSortSirala(siraliListe, aktifSayisi, oyun->tehlikeyeGoreSirala);
    int kilitliHedefId = siraliListe[0].id; // 1. siradaki dusman hedefimiz!

    // Bos mermi yuvasina ozel gudumlu mermi yerlestir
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

            // 5 saniyelik cooldown baslat
            oyun->radarBekleme = RADAR_COOLDOWN_SURESI;
            break;
        }
    }
}

// =========================================================================
// YARDIMCI: RADAR PANELI LISTESINI VE KIRMIZI HEDEF CERCEVESINI GUNCELLE
// TAB ile ham (sirasiz) veya Bubble Sort sirali liste arasinda gecis yapilir.
// =========================================================================
static void RadarListesiniGuncelle(OyunVerisi *oyun) {
    oyun->radarListeSayisi = 0;

    // 1. Tum aktif dusmanlarin tehlike puanini guncelle ve radar listesine kopyala
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        oyun->dusmanlar[i].radarHedefiMi = false; // Once eski isareti temizle

        if (oyun->dusmanlar[i].aktif) {
            oyun->dusmanlar[i].tehlikePuani = TehlikePuaniHesapla(&oyun->dusmanlar[i]);
            oyun->radarListesi[oyun->radarListeSayisi] = oyun->dusmanlar[i];
            oyun->radarListeSayisi++;
        }
    }

    // 2. Sirali mod aciksa Bubble Sort uygula ve 1. siradaki hedefi kirmizi isaretle
    if (oyun->radarSiraliMod && oyun->radarListeSayisi > 0) {
        DusmanlariBubbleSortSirala(oyun->radarListesi, oyun->radarListeSayisi, oyun->tehlikeyeGoreSirala);

        // Siralama sonucunda 0. indekse gelen en tehlikeli dusmani ana dizide isaretle
        int enTehlikeliId = oyun->radarListesi[0].id;
        for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
            if (oyun->dusmanlar[i].aktif && oyun->dusmanlar[i].id == enTehlikeliId) {
                oyun->dusmanlar[i].radarHedefiMi = true;
                break;
            }
        }
    }
}

// =========================================================================
// YARDIMCI: ID'YE GORE AKTIF DUSMAN POINTERI BUL (GUDUMLU MERMI ICIN)
// =========================================================================
static Dusman *IdIleAktifDusmanBul(OyunVerisi *oyun, int hedefId) {
    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        if (oyun->dusmanlar[i].aktif && oyun->dusmanlar[i].id == hedefId) {
            return &oyun->dusmanlar[i];
        }
    }
    return NULL;
}

// =========================================================================
// ANA GUNCELLEME FONKSIYONU: HER KAREDE (60 FPS) CALISIR
// =========================================================================
void OyunuGuncelle(OyunVerisi *oyun, float dt) {
    // 1. Gercek zamanli kronometre ve bekleme surelerini guncelle
    oyun->gecenSure += dt;
    if (oyun->atesBekleme > 0.0f) oyun->atesBekleme -= dt;
    if (oyun->radarBekleme > 0.0f) oyun->radarBekleme -= dt;
    if (oyun->radarBekleme < 0.0f) oyun->radarBekleme = 0.0f;

    // 2. Klavye kontrolleri (W/S veya Yukari/Asagi ile koridor degistirme)
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
        if (oyun->oyuncuKoridor > 1) oyun->oyuncuKoridor--;
    }
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
        if (oyun->oyuncuKoridor < KORIDOR_SAYISI) oyun->oyuncuKoridor++;
    }

    // SPACE ile standart ates etme
    if (IsKeyDown(KEY_SPACE) && oyun->atesBekleme <= 0.0f) {
        StandartAtesEt(oyun);
    }

    // T ile Akilli Radar ozel gudumlu saldirisi (5 saniye cooldown)
    if (IsKeyPressed(KEY_T)) {
        OzelRadarAtesiEt(oyun);
    }

    // TAB ile Radar panelinde HAM (Sirasiz) <-> BUBBLE SORT (Sirali) gecisi
    if (IsKeyPressed(KEY_TAB)) {
        oyun->radarSiraliMod = !oyun->radarSiraliMod;
    }

    // K ile Bubble Sort kriterini degistir: Tehlike Puani <-> Usse Mesafe (X)
    if (IsKeyPressed(KEY_K)) {
        oyun->tehlikeyeGoreSirala = !oyun->tehlikeyeGoreSirala;
    }

    // 3. dalgalar.txt zamanlamasina gore dusmanlari sahneye cikar ve ilerlet
    int kalanDusmanSayisi = 0;

    for (int i = 0; i < oyun->toplamDusmanSayisi; i++) {
        Dusman *d = &oyun->dusmanlar[i];

        // Cikis saniyesi geldiyse dusmani aktif et
        if (!d->dogduMu && oyun->gecenSure >= d->cikisSaniyesi) {
            d->dogduMu = true;
            d->aktif = true;
            if (d->dalgaNo > oyun->ulasilanDalga) {
                oyun->ulasilanDalga = d->dalgaNo;
            }
        }

        // Henuz dogmadiysa veya su an aktifse oyun devam ediyor demektir
        if (!d->dogduMu || d->aktif) {
            kalanDusmanSayisi++;
        }

        // Aktif dusmani gercek zamanli hiziyla sola (usse dogru) hareket ettir
        if (d->aktif) {
            d->x -= d->hiz * dt;

            // Dusman Ana Usse ulastiysa hiz/turune gore kalenin canini azalt ve pasif yap
            if (d->x <= US_X + US_GENISLIK) {
                oyun->usCani -= DusmanUsHasariHesapla(d);
                if (oyun->usCani < 0) oyun->usCani = 0;
                d->aktif = false;
                d->radarHedefiMi = false;
            }
        }
    }

    // 4. Mermileri hareket ettir ve dusmanlarla carpisma kontrolu yap
    for (int i = 0; i < MAX_MERMI; i++) {
        Mermi *m = &oyun->mermiler[i];
        if (!m->aktif) continue;

        if (m->gudumluMu) {
            // Gudumlu mermi: Kilitlendigi hedef dusmana dogru 2B olarak uc
            Dusman *hedef = IdIleAktifDusmanBul(oyun, m->hedefDusmanId);

            if (hedef == NULL) {
                // Hedef yolda yok olduysa mermiyi sonlandir
                m->aktif = false;
                continue;
            }

            float dx = hedef->x - m->x;
            float dy = hedef->y - m->y;
            float mesafe = sqrtf(dx * dx + dy * dy);

            if (mesafe < 24.0f) {
                // Hedefe carpti -> ZORUNLU POINTER FONKSIYONUNU CAGIR
                bool onceAktif = hedef->aktif;
                HasarVer(hedef, m, &oyun->toplamSkor);
                if (onceAktif && !hedef->aktif) {
                    oyun->vurulanDusman++;
                }
            } else {
                // Birim vektor ile hedefe dogru ilerle
                m->x += (dx / mesafe) * m->hiz * dt;
                m->y += (dy / mesafe) * m->hiz * dt;
            }
        } else {
            // Standart mermi: Kendi koridorunda saga dogru duz ilerle
            m->x += m->hiz * dt;

            // Savas alaninin sagindan ciktiysa mermiyi kapat
            if (m->x > OYUN_ALANI_GENISLIK) {
                m->aktif = false;
                continue;
            }

            // Mermi dikdortgeni ile ayni koridordaki aktif dusmanlarin carpismasi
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
                    // Carpisma oldu -> ZORUNLU POINTER FONKSIYONUNU CAGIR
                    bool onceAktif = d->aktif;
                    HasarVer(d, m, &oyun->toplamSkor);
                    if (onceAktif && !d->aktif) {
                        oyun->vurulanDusman++;
                    }
                    break; // Bir mermi tek dusmana carpar
                }
            }
        }
    }

    // 5. Radar paneli listesini ve Bubble Sort hedef isaretlemesini guncelle
    RadarListesiniGuncelle(oyun);

    // 6. Oyun bitti kosullarini kontrol et (Kaybetme veya Kazanma)
    if (oyun->usCani <= 0) {
        oyun->kazandiMi = false;
        oyun->durum = DURUM_OYUN_BITTI;
        YeniSkoruKaydet(oyun); // Skoru savunma_skorlari.txt dosyasina yaz
    } else if (kalanDusmanSayisi == 0 && oyun->toplamDusmanSayisi > 0) {
        oyun->kazandiMi = true;
        oyun->durum = DURUM_OYUN_BITTI;
        YeniSkoruKaydet(oyun); // Skoru savunma_skorlari.txt dosyasina yaz
    }
}
