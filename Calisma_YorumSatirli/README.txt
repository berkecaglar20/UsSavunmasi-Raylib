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
   Proje klasorunde terminali acip asagidaki komutu calistirin (veya derle_windows.bat'a cift tiklayin):

   gcc main.c dosya_ve_siralama.c oyun_mantigi.c arayuz_cizim.c -o us_savunmasi.exe -I"C:\raylib\include" -L"C:\raylib\lib" -lraylib -lopengl32 -lgdi32 -lwinmm -lm
   us_savunmasi.exe

   (Raylib w64devkit standart yapi kullaniyorsa -I"C:\raylib\raylib\src" -L"C:\raylib\raylib\src" kullanilir.)

B) macOS (Homebrew raylib):
   brew install raylib
   chmod +x derle_mac.sh && ./derle_mac.sh

Kontroller:
- W / S veya Yukari / Asagi : 5 koridor arasinda hareket
- SPACE                     : Standart ates etme
- T                         : Akilli Radar / Ozel Gudumlu Saldiri (5 sn cooldown)
- TAB                       : Radar panelinde Ham (Sirasiz) <-> Bubble Sort (Sirali) gecisi
- K                         : Siralama kriteri degistirme (Tehlike Puani <-> Usse Mesafe X)
- F / F11                   : Tam Ekran Ac / Kapat (Mac ve Windows uyumlu)
- ENTER / M / ESC           : Baslat / Ana Menu / Cikis


4. ZORUNLU ISARETCI (POINTER) KULLANIMI
------------------------------------------------------------------------
Dosya    : oyun_mantigi.c
Fonksiyon: void HasarVer(Dusman *hedef, Mermi *m, int *toplamSkor);
Amaci    : Mermi bir dusmana carptiginda, dusmanin canini (hedef->can) azaltmak,
           mermiyi pasif hale getirmek (m->aktif = false) ve dusman yok edildiginde
           oyuncunun toplam skorunu (*toplamSkor) dogrudan bellek adresi uzerinden
           guncellemek icin kullanilmistir. Ayrica oyun durumu (OyunVerisi *oyun) ve
           dosya okuma sayaci (int *toplamDusman) de referansla guncellenmektedir.


5. KULLANILAN .TXT DOSYA FORMATLARI
------------------------------------------------------------------------
A) dalgalar.txt (Harici Okuma - Zorunlu):
   Her satir bir dusmani tanimlar. Rastgele dusman uretilmez.
   Format: DalgaNo CikisSaniyesi Koridor Can Hiz
   Ornek : 1 1.5 1 80 85.0
   - DalgaNo       : Dusmanin ait oldugu dalga numarasi (tamsayi)
   - CikisSaniyesi : Oyunun kacinci saniyesinde sahneye cikacagi (ondalik/saniye)
   - Koridor       : 1 ile 5 arasi serit numarasi
   - Can           : Dusmanin baslangic cani
   - Hiz           : Piksel/saniye (px/sn) cinsinden ilerleme hizi

B) savunma_skorlari.txt (Kalici Yazma ve Okuma):
   Oyun sonunda ulastiginiz dalga, vurulan dusman sayisi ve toplam skor Bubble Sort ile
   buyukten kucuge siralanarak bu dosyaya kaydedilir; oyun acildiginda tekrar okunur.
   Format: Dalga Vurulan Skor
   Ornek : 3 14 1450


6. EKIP GOREV PAYLASIMI
------------------------------------------------------------------------
- Muzaffer Efe Topaloglu (26253076): Veri yapilari (tipler.h), dalgalar.txt okuma,
  savunma_skorlari.txt kalici kayit ve Bubble Sort algoritmalari (dosya_ve_siralama.c).
- Ramazan Iscen (26253056): Gercek zamanli oyun dongusu (main.c), koridor/mermi fizigi,
  Akilli Radar gudumlu saldirisi ve HasarVer pointer fonksiyonu (oyun_mantigi.c).
- Berke Caglar (26253901): Raylib arayuz/HUD, 5 koridor sahnesi, Radar Bubble Sort tablosu,
  ekran filigrani (arayuz_cizim.c), README.txt ve oynanis GIF kaydi.


7. KULLANILAN GORSEL VE FONT KAYNAKLARI
------------------------------------------------------------------------
- Tema: Orta Cag Fantezi Kale Savunmasi (Tas kale duvari, cayir cimen koridorlar,
  ahsap/parsomen arayuz ve arbalet ok cizimleri raylib 2B fonksiyonlariyla yapilmistir).
- Karakter Sprite'lari (Google Gemini / Imagen ile uretilip seffaf PNG'ye donusturulmustur;
  oyun basinda LoadTexture() ile 1 kez yuklenir, kapanista UnloadTexture() ile temizlenir):
  * assets/asker_arbalet.png  (Arbaletli Kale Askeri)
  * assets/goblin_hancer.png  (Hizli Hancerli Goblin)
  * assets/ork_savasci.png    (Orta Kilicli Ork)
  * assets/ogre_gurz.png      (Yavas Agir Gurzlu Ogre)
- Yazi tipi olarak Turkce karakterleri (ç, ğ, ı, İ, ö, ş, ü) destekleyen assets/font.ttf
  (Trebuchet MS Bold) dosyasi LoadFontEx() ile yuklenmektedir.
========================================================================
