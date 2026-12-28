# Kestane

Arch Linux için Türkçe, yerel sohbet uygulaması. GTK 3 ile çalışır. İlk açılışta [Kestane 74M](https://huggingface.co/Fuwia/kestane-74m) modelini indirir. Sonrasında internete ihtiyaç duymaz.

[Arch Linux paketini indir](https://github.com/Fuwia/kestane-app/releases/download/v1.0.0/kestane-1.0.0-1-x86_64.pkg.tar.zst) · [Sürümler](https://github.com/Fuwia/kestane-app/releases) · [GGUF dosyaları](https://huggingface.co/Fuwia/kestane-74m-GGUF)

![Kestane ana ekranı](docs/kestane.png)

## Kurulum

Arch Linux x86_64 ve SSE4.2 destekleyen bir işlemci gerekir. [v1.0.0 sürümünden](https://github.com/Fuwia/kestane-app/releases/tag/v1.0.0) paketi ve `SHA256SUMS` dosyasını aynı klasöre indirin. Paket imzasızdır.

```bash
sha256sum -c SHA256SUMS --ignore-missing
sudo pacman -U ./kestane-1.0.0-1-x86_64.pkg.tar.zst
kestane
```

Kurulumdan sonra uygulamalar menüsünden de Kestane’yi açabilirsiniz. İlk açılışta Q8_0 indirilir. Üst çubuktan başka bir model seçtiğinizde yalnızca seçtiğiniz dosya indirilir. Her dosyanın SHA-256 özeti kontrol edilir.

| Varyant | İndirme | Kullanım |
|---|---:|---|
| Q8_0 | 79,5 MB | Varsayılan |
| Q4_K_M | 51,7 MB | En küçük dosya |
| F16 | 148,7 MB | Özgün yanıtlara en yakın sürüm |

Kestane kısa Türkçe konuşmalar için deneysel bir modeldir. Basit sorularda bile hata yapabilir veya yanıtlarını tekrarlayabilir. [Test sonuçları](https://huggingface.co/Fuwia/kestane-74m#küçük-modellerle-sohbet)

## Sohbet geçmişi

Mesajlar bilgisayarınızda işlenir. Yanıt üretirken bağlama sığan son dört konuşma turu kullanılır. Geçmiş, `$XDG_DATA_HOME/kestane/sohbet.json` dosyasına düz metin olarak yazılır. Varsayılan dizin `~/.local/share/kestane/`. Model dosyaları da buradadır.

Seçili sohbeti silmek için üst çubuktaki çöp kutusunu kullanın. `sudo pacman -R kestane` uygulamayı kaldırır. Model dosyaları ve sohbet geçmişi bilgisayarınızda kalır.

## Kaynaktan derleme

```bash
sudo pacman -S --needed base-devel git cmake ninja
git clone https://github.com/Fuwia/kestane-app.git
cd kestane-app
sh build.sh
sudo pacman -U ./kestane-1.0.0-1-x86_64.pkg.tar.zst
```

`build.sh` betiğini normal kullanıcı olarak çalıştırın. Betik [CyberTofue/llama.cpp](https://github.com/CyberTofue/llama.cpp/tree/05b0251a47c0bfb660ed71246c789eb80cdaadfa) sürümünü indirir, `superintelligence` desteğiyle derler ve `makepkg` ile paket oluşturur. İşletim sistemindeki GTK 3, Python ve PyGObject kullanılır.

Uygulama [Apache 2.0](LICENSE), llama.cpp [MIT](LICENSE-llama.cpp) lisanslıdır. Model ağırlıkları ayrı indirilir. [Model ve tokenizer lisansları](https://huggingface.co/Fuwia/kestane-74m#eğitim-ve-mimari)
