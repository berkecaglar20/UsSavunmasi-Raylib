# Dalga Tabanlı Üs Savunması (Kale Savunması - C & Raylib)

Algoritmalar ve Programlama (C Programlama) dersi dönem projesi (Alternatif 3).

## Oynanış Önizlemesi
![Kale Savunması Oynanış](oynanis.gif)

## Ekip Üyeleri ve Katkıda Bulunanlar
- **Muzaffer Efe Topaloğlu** — `26253076` (`@mtopaloglu26`)
- **Ramazan İşçen** — `26253056` (`@ramazaniscn26`)
- **Berke Çağlar** — `26253901` (`@berkecaglar20`)

## Klasör Yapısı
- **`Calisma_YorumSatirli/`**: Ekip olarak üzerinde çalışabileceğimiz, her fonksiyonu ve kuralı detaylı Türkçe yorum satırlarıyla açıklanmış geliştirme sürümü.
- **`Teslim_YorumSatirsiz/`**: Hocaya teslim edilecek olan, tüm yorum satırlarından arındırılmış temiz sunum sürümü.
- **`Yedek_Orjinal_Karakterler/`**: İlk kaydedilen orijinal orta çağ fantezi karakter görselleri ve yedek sürüm.

## Derleme ve Çalıştırma
- **Windows (`C:\raylib` veya MSYS2):** Ana klasördeki (veya ilgili alt klasördeki) `oyunu_ac.bat` dosyasına çift tıklayın.
- **macOS (`brew install raylib`):** İlk kez indirdiyseniz klasörde terminali açıp `chmod +x oyunu_ac.command && ./oyunu_ac.command` yazın (veya `bash oyunu_ac.command`). Sonraki seferlerde `oyunu_ac.command` dosyasına çift tıklamanız yeterli.
- **Not:** `oyunu_ac.bat` / `oyunu_ac.command` dosyasını klasörden tek başına Masaüstüne taşımayın; Masaüstünden açmak için sağ tık → **Kısayol Oluştur / Make Alias** kullanın.

## Kontroller
- `W` / `S` veya `Yukarı` / `Aşağı`: 5 koridor arasında hareket
- `SPACE`: Arbalet oku ateşle
- `T`: Büyülü güdümlü ok (Akıllı Radar - 5 sn cooldown)
- `TAB`: Radar panelinde Ham (Sırasız) ↔ Bubble Sort (Sıralı) geçişi
- `K`: Sıralama kriteri değiştirme (Tehlike Puanı ↔ Kaleye Mesafe)
- `F` / `F11`: Tam ekran aç / kapat
