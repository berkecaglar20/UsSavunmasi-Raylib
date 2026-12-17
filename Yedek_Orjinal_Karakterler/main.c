#include "tipler.h"

// =========================================================================
// ANA PROGRAM (main.c)
// Pencereyi acar, ana while oyun dongusunu calistirir ve switch yapisiyla
// 3 zorunlu oyun durumunu (Baslik, Oynaniyor, Oyun Bitti) yonetir.
// =========================================================================
int main(void) {
    // 1. Raylib penceresini baslat ve sabit 60 FPS hedefle
    InitWindow(EKRAN_GENISLIK, EKRAN_YUKSEKLIK, "Kale Savunmasi - Orta Cag Fantezi (C & Raylib)");
    SetTargetFPS(60);

    // 2. Tum oyun verilerini tutan ana struct'i olustur, TTF fontu, gorselleri ve dosyalari yukle
    OyunVerisi oyun;
    OyunFontunuYukle(&oyun);      // Font oyun basinda YALNIZCA 1 KEZ yuklenir
    OyunGorselleriniYukle(&oyun); // Sprite PNG'leri oyun basinda YALNIZCA 1 KEZ yuklenir
    OyunuSifirla(&oyun);
    oyun.durum = DURUM_BASLIK;    // Acilis ekranindan basla

    // 3. ANA OYUN DONGUSU (Pencere kapatilana kadar doner)
    while (!WindowShouldClose()) {
        // Iki kare arasindaki gecen gercek sureyi saniye cinsinden al
        float dt = GetFrameTime();

        // --- A. DURUMA GORE GUNCELLEME (UPDATE) ---
        switch (oyun.durum) {
            case DURUM_BASLIK:
                // ENTER tusuna basildiginda dalgalar.txt'yi taze okuyup oyunu baslat
                if (IsKeyPressed(KEY_ENTER) && !oyun.dalgaDosyaHatasi) {
                    OyunuSifirla(&oyun);
                    oyun.durum = DURUM_OYNANIYOR;
                }
                break;

            case DURUM_OYNANIYOR:
                // Tum hareket, carpisma, Bubble Sort ve dosya kontrollerini guncelle
                OyunuGuncelle(&oyun, dt);
                break;

            case DURUM_OYUN_BITTI:
                // ENTER ile hemen yeni oyun baslat
                if (IsKeyPressed(KEY_ENTER)) {
                    OyunuSifirla(&oyun);
                    oyun.durum = DURUM_OYNANIYOR;
                }
                // M ile Ana Menuye (Baslik ekranina) don
                if (IsKeyPressed(KEY_M)) {
                    OyunuSifirla(&oyun);
                    oyun.durum = DURUM_BASLIK;
                }
                break;
        }

        // --- B. DURUMA GORE CIZIM (DRAW) ---
        BeginDrawing();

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

        EndDrawing();
    }

    // 4. Yuklenen sprite dokularini ve TTF fontu bellekten temizle, pencereyi kapat
    OyunGorselleriniTemizle(&oyun);
    OyunFontunuTemizle(&oyun);
    CloseWindow();
    return 0;
}
