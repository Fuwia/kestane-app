pkgname=kestane
pkgver=1.0.0
pkgrel=1
pkgdesc="Kestane 74M ile yerel Türkçe sohbet"
arch=('x86_64')
url="https://huggingface.co/Fuwia/kestane-74m"
license=('Apache-2.0' 'MIT')
depends=('gtk3' 'python-gobject' 'python' 'gcc-libs' 'ca-certificates' 'adwaita-icon-theme')
options=('!strip' '!debug')
package() {
  cd "$startdir"
  install -Dm755 kestane kestane-core -t "$pkgdir/usr/lib/kestane/"
  install -Dm644 style.css kestane.png -t "$pkgdir/usr/lib/kestane/"
  install -Dm644 kestane.desktop "$pkgdir/usr/share/applications/kestane.desktop"
  install -Dm644 kestane.png "$pkgdir/usr/share/pixmaps/kestane.png"
  install -Dm644 LICENSE-llama.cpp "$pkgdir/usr/share/licenses/kestane/LICENSE-llama.cpp"
  install -d "$pkgdir/usr/bin"
  ln -s ../lib/kestane/kestane "$pkgdir/usr/bin/kestane"
}
