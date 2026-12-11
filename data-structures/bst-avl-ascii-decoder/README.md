# İç İçe BST & AVL ASCII Çözücü

`data.txt` dosyasındaki sayıları STL kullanmadan **iç içe BST ve AVL ağaçları** ile işleyip metne dönüştüren bir C++ konsol uygulamasıdır.
Her satırdaki her sayı için bölenlerinden oluşan bir AVL ağacı (`AVLTree`) kurulur ve bu ağaçlar ana sayılarına göre bir ikili arama ağacına (`BSTTree`) eklenir.
Her satırda BST yüksekliği ile en fazla yapraklı AVL ağacının yaprak sayısı toplanıp ASCII karakterine çevrilerek ekrana yazdırılır.

## Çalıştırma (Windows / MinGW)

```bash
mingw32-make            # Derler ve çalıştırır
mingw32-make derle      # Sadece derler
mingw32-make calistir   # Programı çalıştırır
mingw32-make clean      # Derleme dosyalarını temizler
```
