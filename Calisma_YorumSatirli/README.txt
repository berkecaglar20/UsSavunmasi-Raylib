========================================================================
ALGORITMALAR VE PROGRAMLAMA (C PROGRAMLAMA) - DONEM PROJESI README
========================================================================

1. EKIP UYELERI (AD, SOYAD VE OGRENCI NUMARALARI)
------------------------------------------------------------------------
- Uye 1: Muzaffer Efe Topaloglu - 26253076
- Uye 2: Ramazan Iscen - 26253056
- Uye 3: Berke Caglar - 26253901


2. SECILEN PROJE ALTERNATIFI
------------------------------------------------------------------------
Alternatif 3: Dalga Tabanli Us Savunmasi (Strateji ve Aksiyon - Gercek Zamanli)


3. OYUNUN DERLENMESI VE CALISTIRILMASI
------------------------------------------------------------------------
A) Windows Laboratuvar Ortami (MinGW-w64 GCC | raylib 5.x | C:\raylib):
   Proje klasorunde oyunu_ac.bat dosyasina cift tiklayin veya terminali acip
   asagidaki komutu calistirin:

   gcc kale_savunmasi.c -o kale_savunmasi.exe -O2 -Wall -Wextra -I"C:\raylib\include" -L"C:\raylib\lib" -lraylib -lopengl32 -lgdi32 -lwinmm -lm
   kale_savunmasi.exe

   (Raylib w64devkit standart yapi kullaniyorsa -I"C:\raylib\raylib\src" -L"C:\raylib\raylib\src" kullanilir.)

B) macOS (Homebrew raylib):
   brew install raylib
   chmod +x oyunu_ac.command && ./oyunu_ac.command
   (veya dogrudan derlemek icin:
   clang kale_savunmasi.c -o kale_savunmasi -O2 -Wall -Wextra -I"$(brew --prefix raylib)/include" -L"$(brew --prefix raylib)/lib" -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -lm && ./kale_savunmasi)

Kontroller:
- W / S veya Yukari / Asagi : 5 koridor arasinda hareket
- SPACE                     : Standart arbalet oku atesleme
- T                         : Akilli Radar / Buyulu Gudumlu Ok (5 sn cooldown)
- TAB                       : Radar panelinde Ham (Sirasiz) <-> Bubble Sort (Sirali) gecisi
- K                         : Siralama kriteri degistirme (Tehlike Puani <-> Kaleye Mesafe X)
- F / F11                   : Tam Ekran Ac / Kapat (Mac ve Windows uyumlu)
- ENTER / M / ESC           : Baslat / Ana Menu / Cikis


4. ZORUNLU ISARETCI (POINTER) KULLANIMI
------------------------------------------------------------------------
Dosya    : kale_savunmasi.c
Fonksiyon: void HasarVer(Dusman *hedef, Mermi *m, int *toplamSkor);
Amaci    : Mermi bir dusmana carptiginda, dusmanin canini (hedef->can) azaltmak,
           mermiyi pasif hale getirmek (m->aktif = false) ve dusman yok edildiginde
           oyuncunun toplam skorunu (*toplamSkor) dogrudan bellek adresi uzerinden
           guncellemek icin kullanilmistir. Ayrica oyun durumu (OyunVerisi *oyun) ve
           dalga okuma sayaci (int *toplamDusman) de isaretci yoluyla guncellenir.


5. KULLANILAN .TXT DOSYA FORMATLARI
------------------------------------------------------------------------
A) dalgalar.txt (Harici Okuma - Zorunlu):
   Her satir bir dusmani tanimlar. Rastgele dusman (rand) uretilmez.
   Format: DalgaNo CikisSaniyesi Koridor Can Hiz
   Ornek : 1 1.2 1 60 125.0
   - DalgaNo       : Dusmanin ait oldugu dalga numarasi (tamsayi)
   - CikisSaniyesi : Oyunun kacinci saniyesinde sahneye cikacagi (ondalik/saniye)
   - Koridor       : 1 ile 5 arasi serit numarasi
   - Can           : Dusmanin baslangic cani
   - Hiz           : Piksel/saniye (px/sn) cinsinden ilerleme hizi

B) savunma_skorlari.txt (Kalici Yazma ve Okuma):
   Oyun sonunda ulasilan dalga, vurulan dusman sayisi ve toplam skor Bubble Sort ile
   buyukten kucuge siralanarak bu dosyaya kaydedilir; oyun acildiginda tekrar okunur.
   Format: Dalga Vurulan Skor
   Ornek : 3 17 3075


6. EKIP GOREV PAYLASIMI
------------------------------------------------------------------------
- Muzaffer Efe Topaloglu (26253076): Veri yapilari (Dusman, Mermi, SkorKaydi,
  OyunVerisi), dalgalar.txt okuma, savunma_skorlari.txt kalici kayit ve
  Bubble Sort siralama algoritmalari (kale_savunmasi.c dosya ve siralama kismi).
- Ramazan Iscen (26253056): Gercek zamanli oyun dongusu, koridor/mermi fizigi,
  Akilli Radar gudumlu saldirisi ve zorunlu HasarVer pointer fonksiyonu
  (kale_savunmasi.c oyun mantigi kismi).
- Berke Caglar (26253901): Raylib arayuz/HUD, 5 koridor sahnesi, Radar Bubble Sort
  tablosu, ekran filigrani, tam ekran olcekleme (kale_savunmasi.c arayuz kismi),
  README.txt ve oynanis.gif kaydi.


7. KULLANILAN GORSEL VE FONT KAYNAKLARI
------------------------------------------------------------------------
- Tema: Orta Cag Fantezi Kale Savunmasi (Tas kale duvari, cayir cimen koridorlar,
  ahsap/parsomen arayuz ve ok cizimleri raylib 2B fonksiyonlariyla yapilmistir).
- Karakter Sprite'lari (Google Gemini / Imagen ile uretilip seffaf PNG'ye donusturulmustur;
  oyun basinda LoadTexture() ile 1 kez yuklenir, kapanista UnloadTexture() ile temizlenir):
  * assets/asker_arbalet.png  (Arbaletli Kale Askeri)
  * assets/goblin_hancer.png  (Hizli Hancerli Goblin - 10 Kale Hasari)
  * assets/ork_savasci.png    (Orta Kilicli Ork - 20 Kale Hasari)
  * assets/ogre_gurz.png      (Yavas Agir Gurzlu Ogre - 35 Kale Hasari)
- Yazi tipi olarak Turkce karakterleri (c, g, i, I, o, s, u) destekleyen
  assets/font.ttf (Trebuchet MS Bold) dosyasi LoadFontEx() ile yuklenmektedir.
========================================================================
