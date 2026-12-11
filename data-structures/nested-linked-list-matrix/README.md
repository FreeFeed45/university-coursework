# İç İçe Bağlı Liste Matris Yöneticisi

`matrixes.txt` dosyasındaki matrisleri STL kullanmadan **iç içe çift yönlü bağlı listelerde** tutan bir C++ konsol uygulamasıdır.
Dış liste matrisleri (`MainDoublyLinkedList`), iç liste ise her matrisin boyutlarını ve elemanlarını (`MatrixDoublyLinkedList`) saklar.
Terminal arayüzü üzerinden matrisler arasında gezilebilir, rastgele matris eklenebilir, satır/sütun silinebilir, kare matrislerde satır-sütun yer değiştirilebilir; çıkışta tüm matrisler ortalamalarına göre sıralanıp dosyaya geri kaydedilir.

## Çalıştırma (Windows / MinGW)

```bash
mingw32-make hepsi      # Derler ve çalıştırır
mingw32-make derle      # Sadece derler
mingw32-make calistir   # Programı çalıştırır
mingw32-make clean      # Derleme dosyalarını temizler
```
