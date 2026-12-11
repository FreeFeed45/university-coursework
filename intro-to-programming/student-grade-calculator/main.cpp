#include <sstream> // stringstream kullanmak için gereklidir (dolaylı yoldan setprecision için)
#include <cmath> //pow ve sqrt (kare alma ve karekök alma) işlemleri için gerekli olabilir.
#include <iostream>
#include <string> // doubleyi stringe dönüştürüp işlem yapabilmemizi sağlar.
#include <cstdlib>
#include <clocale>
#include <ctime>
#include <iomanip>
using namespace std;

struct Ogrenci
{
    double final;
    double vize;
    double odev1;
    double odev2;
    double proje;
    double senesonuortalama;
    string telno;
    string isim;
    string sehir;
    string ders;
}ogr[100]; // 100 öğrenci bilgileri, tanımlanmış, değer vermeye müsait durumda

double yiliciortalama = 0; //1 den fazla kez YiliciHesapla fonksiyonunu çalıştırıp da boşa RAM harcamamızı önlemek için, globalde tanımlıyoruz
double gecicisapma = 0; //Sapmayı fonksiyon içinde hesaplıyacağımız için globalde tanımlıyoruz ki main de kullanabilelim
double yilicinot[100]; //Tüm öğrencilerin notunu saklayacak yilicinot dizisini globalde tanımlıyoruz ki 2 fonksiyonda da kullanabilelim ve işimizi kolaylaştırsın
string meraklisinabilgiler[9][2] = { "AA", "0", "BA", "0", "BB", "0", "CB", "0", "CC", "0", "DC", "0", "DD", "0", "FD", "0", "FF", "0" };

double YiliciHesapla(double vizeagirlik, double odev1agirlik, double odev2agirlik, double projeagirlik) //Ağırlıkları parametre olan yilicinot hesaplayıcı fonksiyonumuz
{
    double agirliktoplam = vizeagirlik + odev1agirlik + odev2agirlik + projeagirlik;
    double geciciyiliciortalama = 0;
    string isimler[30] = { "Ahmet", "Mehmet", "Can", "Emre", "Burak", "Kerem", "Ege", "Mert", "Arda", "Yusuf", "Deniz", "Onur", "Kaan", "Alp", "Baran", "Zeynep", "Elif", "İrem", "Defne", "Ece", "Melisa", "Aslı", "Duru", "Selin", "Ceren", "Su", "Lina", "Azra", "Yağmur", "Alara" };
    string telnolari[100] = { "05321234567","05419876543","05061239876","05531234567","05381239876","05491234598","05051239875","05519876543","05361234598","05431239875",
                              "05079876543","05571234598","05349876543","05451239876","05031234598","05591239876","05311239876","05461234567","05091239876","05551234567",
                              "05359876543","05471234598","05041239876","05531239875","05391234598","05419876543","05061234567","05581239875","05321239876","05491234567",
                              "05051234598","05519876543","05381239875","05431234598","05071239876","05571239876","05349876543","05451234567","05031239875","05591234598",
                              "05311234567","05461239876","05091234598","05551239875","05359876543","05471234567","05041239875","05531234598","05391239876","05419876543",
                              "05061239898","05581239876","05321234598","05491239875","05051239876","05519876567","05381234567","05431239876","05071239875","05571234598",
                              "05349876567","05451239898","05031239876","05591234567","05311239898","05461234598","05091239876","05551234598","05359876567","05471239876",
                              "05041239898","05531234567","05391239898","05419876567","05061234598","05581239898","05321239867","05491234598","05051239898","05519876598",
                              "05381239898","05431239898","05071239898","05571239867","05349876598","05451239876","05031239898","05591239898","05311239867","05461239867",
                              "05091239898","05551239867","05359876598","05471239898","05041239867","05531239898","05391239867","05419876598","05061239867","05581239867" };
    string sehirler[20] = { "İstanbul", "Ankara", "İzmir", "Bursa", "Adana", "Antalya", "Konya", "Gaziantep", "Kayseri", "Mersin", "Samsun", "Trabzon", "Erzurum", "Diyarbakır", "Şanlıurfa", "Balıkesir", "Kocaeli", "Hatay", "Eskişehir", "Malatya" };
    string dersler[7] = { "Matematik 1", "Fizik 1", "Bilgisayar Mühendisliğine Giriş", "Programcılığa Giriş", "İngilizce", "Türk Dili", "Lineer Cebir" };
    string herkesindersiortak = dersler[rand() % 7]; //herkesin dersi ortak olucağı için önce 7 dersten birini seçiyor, sonrasında bu dersi tüm öğrencilere atıyor.
    for (int i = 0; i < 100; i++)
    {
        ogr[i].final = rand() % 101;
        ogr[i].vize = rand() % 101;
        ogr[i].odev1 = rand() % 101;
        ogr[i].odev2 = rand() % 101;
        ogr[i].proje = rand() % 101;
        ogr[i].isim = isimler[rand() % 30];
        ogr[i].telno = telnolari[rand() % 100];
        ogr[i].sehir = sehirler[rand() % 20];
        ogr[i].ders = herkesindersiortak;
        yilicinot[i] = (ogr[i].vize * vizeagirlik + ogr[i].odev1 * odev1agirlik + ogr[i].odev2 * odev2agirlik + ogr[i].proje * projeagirlik) / agirliktoplam;
        geciciyiliciortalama = geciciyiliciortalama + yilicinot[i];
    }
    yiliciortalama = geciciyiliciortalama / 100;
    return yiliciortalama;
} //Bu fonksiyonda öğrenci bilgilerini notları 0 ila 100 arası, telefon numaralarını 100 elemanlı diziden rastgele seçicek şekilde, şehir ve isimler de benzer şekilde olmak üzere değer veriyoruz, yiliciortalama mızı döndürüyoruz ve fonksiyonu 1 den fazla kez kullanmamızı engellemek için globalde tanımladığımız yiliciortalama ya değer veriyoruz.

string BasariNotu(double finalagirlik, double yiliciagirlik)
{
    gecicisapma = 0; // Şu anlık bir işlevi yok, ama eğer kodun ilerleyin düzeylerinde Basarinotu fonksiyonunu tekrardan çağırırsak gecicisapma eskisinden devam eder ve istenmedik bir sonuç çıkartabilir.
    double agirliktoplam2 = finalagirlik + yiliciagirlik;
    double harfnotudouble = 0;
    string harfnotustring;

    for (int i = 0; i < 100; i++)
    {
        ogr[i].senesonuortalama = (ogr[i].final * finalagirlik + yilicinot[i] * yiliciagirlik) / agirliktoplam2;
        if (ogr[i].senesonuortalama >= 90)
        {
            harfnotudouble = harfnotudouble + 4;
            meraklisinabilgiler[0][1] = to_string(stoi(meraklisinabilgiler[0][1]) + 1);
        }
        else if (ogr[i].senesonuortalama >= 85)
        {
            harfnotudouble = harfnotudouble + 3.5;
            meraklisinabilgiler[1][1] = to_string(stoi(meraklisinabilgiler[1][1]) + 1);
        }
        else if (ogr[i].senesonuortalama >= 80)
        {
            harfnotudouble = harfnotudouble + 3;
            meraklisinabilgiler[2][1] = to_string(stoi(meraklisinabilgiler[2][1]) + 1);
        }
        else if (ogr[i].senesonuortalama >= 75)
        {
            harfnotudouble = harfnotudouble + 2.5;
            meraklisinabilgiler[3][1] = to_string(stoi(meraklisinabilgiler[3][1]) + 1);
        }
        else if (ogr[i].senesonuortalama >= 65)
        {
            harfnotudouble = harfnotudouble + 2;
            meraklisinabilgiler[4][1] = to_string(stoi(meraklisinabilgiler[4][1]) + 1);
        }
        else if (ogr[i].senesonuortalama >= 58)
        {
            harfnotudouble = harfnotudouble + 1.5;
            meraklisinabilgiler[5][1] = to_string(stoi(meraklisinabilgiler[5][1]) + 1);
        }
        else if (ogr[i].senesonuortalama >= 50)
        {
            harfnotudouble = harfnotudouble + 1;
            meraklisinabilgiler[6][1] = to_string(stoi(meraklisinabilgiler[6][1]) + 1);
        }
        else if (ogr[i].senesonuortalama >= 40)
        {
            harfnotudouble = harfnotudouble + 0.5;
            meraklisinabilgiler[7][1] = to_string(stoi(meraklisinabilgiler[7][1]) + 1);
        }
        else
        {
            harfnotudouble = harfnotudouble + 0;
            meraklisinabilgiler[8][1] = to_string(stoi(meraklisinabilgiler[8][1]) + 1);
        }
        gecicisapma += pow(ogr[i].senesonuortalama - yiliciortalama, 2);
    }
    double harfnotuortalama = harfnotudouble / 100;
    if (harfnotuortalama == 4) harfnotustring = "AA";
    else if (harfnotuortalama >= 3.5) harfnotustring = "BA";
    else if (harfnotuortalama >= 3) harfnotustring = "BB";
    else if (harfnotuortalama >= 2.5) harfnotustring = "CB";
    else if (harfnotuortalama >= 2) harfnotustring = "CC";
    else if (harfnotuortalama >= 1.5) harfnotustring = "DC";
    else if (harfnotuortalama >= 1) harfnotustring = "DD";
    else if (harfnotuortalama >= 0.5) harfnotustring = "FD";
    else harfnotustring = "FF";
    ostringstream ssprecision3harfnotuo; //harfnotuortalama virgülden sonra 3 hane gözüksün ve görsel kalitesi çok bozulmasın diye kullanılmış kod.
    ssprecision3harfnotuo << fixed << setprecision(3) << harfnotuortalama;
    string basarinotu = ssprecision3harfnotuo.str() + " " + harfnotustring;
    return basarinotu;
} // Final ve yilicinot un ağırlıklarının parametre olduğu bu fonksiyonumuzda, üniversite yönetmeliğini kaynak alarak sene sonu notuna göre önce harfnotudouble ile harf notu verdik, sonra da harf notuna bağlı olarakdan hangi harfe tekabül ediyorsa harfnotustring değerimizi bulduk, ikisini de aynanda döndürebilmek için ikisini de basarinotu değişkenimize atarak ikisini birden döndürmüş olduk.


int main()
{
    srand(time(0)); // her açtığımızdaki random sayımızı resetlemek için kullandığımızı kod
    setlocale(LC_ALL, "Turkish");
    YiliciHesapla(6, 1, 1, 2); // yilicihesapla fonksiyonumuzu çalıştırıyoruz ve yiliciortalama sını döndürerek bir değer veriyoruz
    string basarinotu = BasariNotu(1, 1); // YiliciHesapla fonksiyonumuzdan sonra basarinotu fonksiyonunu çalıştırıyoruz ve basarinotu nu hem sayısal hem sözel olarak döndürüyoruz, eğer önce BasariNotu nu çalıştırsaydık bu sefer bazı değişkenler henüz değeri atanmamış olucaktı ve istemediğimiz sonuçlara ulaşıcaktık.
    double sapma = sqrt(gecicisapma / 100);
    cout << "\'" << ogr[0].ders << "\'" << " dersi ile ilgili bilgiler: \n" << "------------------------------------------------\n" << left << setw(24) << "Sınıf ortalaması: " << fixed << setprecision(2) << yiliciortalama << setw(25) << "\nSınıf harf ortalaması: " << basarinotu << "\nSınıf standart sapması: " << sapma << "\n------------------------------------------------\n"; //değerlerin konsola yazdırılması, basarinotu diye string atamamızın sebebi fonksiyonu 2 kere çağırmayı engellemek.
    cout << "Meraklısı için ekstra bilgiler:\n" << "------------------------------------------------\n";
    for (int i = 0; i < 9; i++)
    {
        cout << meraklisinabilgiler[i][0] + " notu alan toplam " + meraklisinabilgiler[i][1] + " öğrenci vardır." << endl;
    }
    cout << "------------------------------------------------\n";
    return 0;
}
