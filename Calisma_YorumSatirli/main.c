#include "tipler.h"

// =========================================================================
// ANA PROGRAM (main.c)
// Pencereyi acar, sanal cozunurluk (1200x700) tuvalini olusturur ve
// Mac / Windows tam ekran gecisi (F / F11 veya yesil pencere dugmesi) ile
// goruntuyu bozulmadan ekrana olcekler.
// =========================================================================
int main(void) {
    // 1. Pencereyi yeniden boyutlandirilabilir (Mac yesil tam ekran tusu uyumlu) ayarla
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);

    // Raylib penceresini baslat, minimum boyut ver ve sabit 60 FPS hedefle
    InitWindow(EKRAN_GENISLIK, EKRAN_YUKSEKLIK, "Kale Savunmasi - Orta Cag Fantezi (C & Raylib)");
    SetWindowMinSize(960, 560);
    SetTargetFPS(60);

    // Tum cizimlerin yapilacagi sabit 1200x700 sanal ekran (RenderTexture2D)
    // Boylece Mac tam ekranda (1512x982) veya herhangi bir monitorde oran bozulmaz.
    RenderTexture2D sanalEkran = LoadRenderTexture(EKRAN_GENISLIK, EKRAN_YUKSEKLIK);
    SetTextureFilter(sanalEkran.texture, TEXTURE_FILTER_BILINEAR);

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

        // F veya F11 tusu ile Mac/Windows tam ekran (Borderless Windowed) ac/kapat
        if (IsKeyPressed(KEY_F) || IsKeyPressed(KEY_F11)) {
            ToggleBorderlessWindowed();
        }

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

        // --- B. ONCE 1200x700 SANAL EKRANA CIZ ---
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

        // --- C. SANAL EKRANI PENCERE / TAM EKRAN BOYUTUNA ORANTILI OLCEKLE ---
        BeginDrawing();
        ClearBackground((Color){ 28, 19, 13, 255 }); // Kenar bosluklari koyu mese renginde

        float pencereG = (float)GetScreenWidth();
        float pencereY = (float)GetScreenHeight();
        float olcekX = pencereG / (float)EKRAN_GENISLIK;
        float olcekY = pencereY / (float)EKRAN_YUKSEKLIK;
        float olcek = (olcekX < olcekY) ? olcekX : olcekY;

        float hedefG = (float)EKRAN_GENISLIK * olcek;
        float hedefY = (float)EKRAN_YUKSEKLIK * olcek;
        float hedefX = (pencereG - hedefG) * 0.5f;
        float hedefYPos = (pencereY - hedefY) * 0.5f;

        // OpenGL framebuffer Y ekseni ters oldugu icin kaynak yuksekligi eksi (-) verilir
        Rectangle kaynak = { 0.0f, 0.0f, (float)sanalEkran.texture.width, -(float)sanalEkran.texture.height };
        Rectangle hedef  = { hedefX, hedefYPos, hedefG, hedefY };
        DrawTexturePro(sanalEkran.texture, kaynak, hedef, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);

        EndDrawing();
    }

    // 4. Sanal ekran, sprite dokulari ve TTF fontu bellekten temizle, pencereyi kapat
    UnloadRenderTexture(sanalEkran);
    OyunGorselleriniTemizle(&oyun);
    OyunFontunuTemizle(&oyun);
    CloseWindow();
    return 0;
}
