#include "tipler.h"

int main(void) {

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);

    InitWindow(EKRAN_GENISLIK, EKRAN_YUKSEKLIK, "Kale Savunmasi - Orta Cag Fantezi (C & Raylib)");
    SetWindowMinSize(960, 560);
    SetTargetFPS(60);

    RenderTexture2D sanalEkran = LoadRenderTexture(EKRAN_GENISLIK, EKRAN_YUKSEKLIK);
    SetTextureFilter(sanalEkran.texture, TEXTURE_FILTER_BILINEAR);

    OyunVerisi oyun;
    OyunFontunuYukle(&oyun);
    OyunGorselleriniYukle(&oyun);
    OyunuSifirla(&oyun);
    oyun.durum = DURUM_BASLIK;

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        if (IsKeyPressed(KEY_F) || IsKeyPressed(KEY_F11)) {
            ToggleBorderlessWindowed();
        }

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

                if (IsKeyPressed(KEY_ENTER)) {
                    OyunuSifirla(&oyun);
                    oyun.durum = DURUM_OYNANIYOR;
                }

                if (IsKeyPressed(KEY_M)) {
                    OyunuSifirla(&oyun);
                    oyun.durum = DURUM_BASLIK;
                }
                break;
        }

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

        BeginDrawing();
        ClearBackground((Color){ 28, 19, 13, 255 });

        float pencereG = (float)GetScreenWidth();
        float pencereY = (float)GetScreenHeight();
        float olcekX = pencereG / (float)EKRAN_GENISLIK;
        float olcekY = pencereY / (float)EKRAN_YUKSEKLIK;
        float olcek = (olcekX < olcekY) ? olcekX : olcekY;

        float hedefG = (float)EKRAN_GENISLIK * olcek;
        float hedefY = (float)EKRAN_YUKSEKLIK * olcek;
        float hedefX = (pencereG - hedefG) * 0.5f;
        float hedefYPos = (pencereY - hedefY) * 0.5f;

        Rectangle kaynak = { 0.0f, 0.0f, (float)sanalEkran.texture.width, -(float)sanalEkran.texture.height };
        Rectangle hedef  = { hedefX, hedefYPos, hedefG, hedefY };
        DrawTexturePro(sanalEkran.texture, kaynak, hedef, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);

        EndDrawing();
    }

    UnloadRenderTexture(sanalEkran);
    OyunGorselleriniTemizle(&oyun);
    OyunFontunuTemizle(&oyun);
    CloseWindow();
    return 0;
}
