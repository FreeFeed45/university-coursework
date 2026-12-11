#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <clocale>
#include <cstdio>
#include <conio.h>
using namespace std;

void ekonomi(); // tanınmış, sonradan nasıl çalışılacağı verilmiş (main altında)

void masaveikramlar() { /*masadaki ikramların ve aksesuarların determine olduğu fonksiyon, nasıl çalıştığını kısaca açıklayayım :
    davetliler.txt klasoründeki sabit kısımlar sabit, hiçbir zaman değişmez o yüzden hey şeyi buna taban alarak yapmışız, satırı okuyoruz ve sonra sabit kısmı çıkartıyoruz ki
    kullanıcının girdiği değişkenimizi bulalım ve işlem yapalım */

    ifstream davetliler;
    string satir;
    int kisisayisi = 0;
    int damatsayisi = 0;
    int gelinsayisi = 0;
    string gelindamatsabitkisim = "Kişi gelin tarafı mı damat tarafı mı : ";
    string isimsabitkisim = "Kişinin ismi ve soy ismi: ";
    size_t uzunluk = isimsabitkisim.length();
    size_t uzunluk2 = gelindamatsabitkisim.length();
    davetliler.open("Davetliler.txt");
    while (getline(davetliler, satir)) {
        if (satir.find(isimsabitkisim) != string::npos) {
            kisisayisi++;
        }
    }
    string* davetliisimleri = new string[kisisayisi];
    davetliler.close();
    davetliler.open("Davetliler.txt");
    int i = 0;
    while (getline(davetliler, satir)) {
        if (satir.find(isimsabitkisim) != string::npos) {
            davetliisimleri[i] = satir.substr(uzunluk);
            i++;
        }
        if (satir.find(gelindamatsabitkisim) != string::npos) {
            if (satir.substr(uzunluk2) == "Damat") {
                damatsayisi++;
            }
        }
    }
    gelinsayisi = kisisayisi - damatsayisi;
    string* damattarafi = new string[damatsayisi];
    string* gelintarafi = new string[gelinsayisi];

    davetliler.close();
    davetliler.open("Davetliler.txt");
    int a = 0;
    int gelinindis = 0;
    int damatindis = 0;
    while (getline(davetliler, satir)) {
        if (satir.find(gelindamatsabitkisim) != string::npos) {
            if (satir.substr(uzunluk2) == "Damat") {
                damattarafi[damatindis++] = davetliisimleri[a++];
            }
            else if (satir.substr(uzunluk2) == "Gelin") {
                gelintarafi[gelinindis++] = davetliisimleri[a++];
            }
        }
    }
    davetliler.close();
    ofstream masalar("Masalar.txt");
    string secenek;
    char evethayir;
    bool devamet;
    int adet;
    int masakapasitesi = 4;
    for (int i = 0; i < gelinsayisi; i += masakapasitesi) {
        cout << "Gelin tarafı " << (i / masakapasitesi) + 1 << ". Masa: ";
        masalar << "Gelin tarafı " << (i / masakapasitesi) + 1 << ". Masa: ";
        for (int j = i; j < i + masakapasitesi && j < gelinsayisi; j++) {
            cout << gelintarafi[j] << (j == i + masakapasitesi - 1 || j == gelinsayisi - 1 ? "." : ", ");
            masalar << gelintarafi[j] << (j == i + masakapasitesi - 1 || j == gelinsayisi - 1 ? "." : ", ");
        }
        do {
            cout << endl << "Masaya hangi yemek ikram edilecektir? (Nohut, Sarma, Kofte, Pilav, Yok) "; cin >> secenek;
            if (secenek == "Yok") {
                masalar << endl << (i / masakapasitesi) + 1 << ". Masaya yemek ikramı yoktur."; break;
            }
            cout << endl << "Masaya kaç adet " << secenek << " ikram edilecektir?"; cin >> adet;
            masalar << endl << (i / masakapasitesi) + 1 << ". Masaya ikram edilecek yemekler: " << adet << " " << secenek;
            while (true) {
                cout << endl << "Masaya başka bir yemek ikramı olucak mı? (E/H) "; evethayir = _getche();
                if (evethayir == 'E' || evethayir == 'H') {
                    break;
                }
                else {
                    cout << "Sadece E/H giriniz." << endl;
                }
            }
            if (evethayir == 'E') {
                devamet = true;
                masalar << ", ";
            }
            else if (evethayir == 'H') {
                devamet = false;
                masalar << ".";
                break;
            }
        } while (devamet == true);

        do {
            cout << endl << "Masada hangi aksesuar bulunur? (Cicek, Mum, Vazo, Yok) "; cin >> secenek;
            if (secenek == "Yok") {
                masalar << endl << (i / masakapasitesi) + 1 << ". Masada aksesuar yoktur." << endl; break;
            }
            cout << endl << "Masada kaç adet " << secenek << " bulunur?"; cin >> adet;
            masalar << endl << (i / masakapasitesi) + 1 << ". Masada bulunan aksesuarlar: " << adet << " " << secenek;
            while (true) {
                cout << endl << "Masada başka aksesuar bulunur mu? (E/H) "; evethayir = _getche(); cout << endl;
                if (evethayir == 'E' || evethayir == 'H') {
                    break;
                }
                else {
                    cout << "Sadece E/H giriniz." << endl;
                }
            }
            if (evethayir == 'E') {
                devamet = true;
                masalar << ", ";
            }
            else if (evethayir == 'H') {
                devamet = false;
                masalar << "." << endl;
                break;
            }
        } while (devamet == true);
    }

    for (int i = 0; i < damatsayisi; i += masakapasitesi) {
        cout << "Damat tarafı " << (i / masakapasitesi) + 1 << ". Masa: ";
        masalar << "Damat tarafı " << (i / masakapasitesi) + 1 << ". Masa: ";
        for (int j = i; j < i + masakapasitesi && j < damatsayisi; j++) {
            cout << damattarafi[j] << (j == i + masakapasitesi - 1 || j == damatsayisi - 1 ? "." : ", ");
            masalar << damattarafi[j] << (j == i + masakapasitesi - 1 || j == damatsayisi - 1 ? "." : ", ");
        }
        do {
            cout << endl << "Masaya hangi yemek ikram edilecektir? (Nohut, Sarma, Kofte, Pilav, Yok) "; cin >> secenek;
            if (secenek == "Yok") {
                masalar << endl << (i / masakapasitesi) + 1 << ". Masaya yemek ikramı yoktur."; break;
            }
            cout << endl << "Masaya kaç adet " << secenek << " ikram edilecektir?"; cin >> adet;
            masalar << (i / masakapasitesi) + 1 << ". Masaya ikram edilecek yemekler: " << adet << " " << secenek;
            while (true) {
                cout << endl << "Masaya başka bir yemek ikramı olucak mı? (E/H) "; evethayir = _getche();
                if (evethayir == 'E' || evethayir == 'H') {
                    break;
                }
                else {
                    cout << "Sadece E/H giriniz." << endl;
                }
            }
            if (evethayir == 'E') {
                devamet = true;
                masalar << ", ";
            }
            else if (evethayir == 'H') {
                devamet = false;
                masalar << ".";
                break;
            }
        } while (devamet == true);

        do {
            cout << endl << "Masada hangi aksesuar bulunur? (Cicek, Mum, Vazo, Yok) "; cin >> secenek;
            if (secenek == "Yok") {
                masalar << endl << (i / masakapasitesi) + 1 << ". Masada aksesuar yoktur." << endl; break;
            }
            cout << endl << "Masada kaç adet " << secenek << " bulunur?"; cin >> adet;
            masalar << endl << (i / masakapasitesi) + 1 << ". Masada bulunan aksesuarlar: " << adet << " " << secenek;
            while (true) {
                cout << endl << "Masada başka aksesuar bulunur mu? (E/H) "; evethayir = _getche();
                if (evethayir == 'E' || evethayir == 'H') {
                    break;
                }
                else {
                    cout << "Sadece E/H giriniz." << endl;
                }
            }
            if (evethayir == 'E') {
                devamet = true;
                masalar << ", ";
            }
            else if (evethayir == 'H') {
                devamet = false;
                masalar << "." << endl << endl;
                break;
            }
        } while (devamet == true);
    }
    delete[] gelintarafi;
    delete[] davetliisimleri;
    delete[] damattarafi;
    masalar.close();
    cout << "Bilgiler başarıyla değiştirildi.";
    ekonomi(); // en son ekonomi fonksiyonunu tekrardan uğramamız gerek tabikide
}




void listeekleyici() { // davetliler.txt listesine birisini eklemek için verilmiş fonksiyon, çok kolay bir şekilde kullanıcadan bilgileri alıp dosyaya aktarıyor

    ofstream davetliekle("Davetliler.txt", ios::app);
    string eklenenisim;
    string eklenenyakinlik;
    string eklenentelno;
    string eklenengelindamat;
    cout << "Kişinin ismi ve soyismi nedir? ";  getline(cin >> ws, eklenenisim);
    cout << "Kişinin yakınlığı nedir? ";  getline(cin >> ws, eklenenyakinlik);
    cout << "Kişinin telefon numarası nedir? ";  getline(cin >> ws, eklenentelno);
    cout << "Kişi damat tarafından mı, gelin tarafından mı? (Damat/Gelin) "; getline(cin >> ws, eklenengelindamat);
    bool devamediliyor = true;
    bool degisti = false;
    char evethayir;
    do {


        cout << "Bu kişiyi eklemek istediğinizden emin misiniz? (E/H) "; evethayir = _getche();
        if (evethayir == 'E') {
            degisti = true; devamediliyor = true; break;
        }
        else if (evethayir == 'H') {
            cout << endl; devamediliyor = false; break;
        }
        else cout << "Sadece E/H giriniz. " << endl;
    } while (true);
    while (devamediliyor) {
        davetliekle << "Kişinin ismi ve soy ismi: " << eklenenisim << endl;
        davetliekle << "Kişinin yakınlığı : " << eklenenyakinlik << endl;
        davetliekle << "Kişinin telefon numarası : " << eklenentelno << endl;
        davetliekle << "Kişi gelin tarafı mı damat tarafı mı : " << eklenengelindamat << endl;
        break;
    }
    davetliekle.close();
    if (degisti == true) {
        cout << endl << endl << "Masa düzeni değişti, lütfen tekrardan ikramları giriniz." << endl;
        masaveikramlar();
    }

}
void listecikartici() { //listeden çıkartan fonksiyon, kullanıcdan isim alıp o isim ile ilgili detaylarını kullanıcı önüne veriyor ve sonrasında silmek ister ise "E" veya istemez ise "H" cevabı bekliyor ve öyle işlem yapıyor

    cout << "Çıkarılacak kişinin ismini ve soyismini giriniz "; string isimsoyisim; getline(cin >> ws, isimsoyisim);
    ifstream davetlioku("Davetliler.txt");
    string satir;
    bool degisti = false;
    bool bulundu = false;
    while (getline(davetlioku, satir)) {
        if (satir.find(isimsoyisim) != string::npos) {

            cout << satir << endl;
            string yakinlik, tel, gelindamat;
            getline(davetlioku, yakinlik);
            getline(davetlioku, tel);
            getline(davetlioku, gelindamat);
            cout << yakinlik << endl;
            cout << tel << endl;
            cout << gelindamat << endl;
            bulundu = true;
            break;
        }
    }
    if (bulundu == false) {
        cout << "Davetli bulunamadı. ";
    }
    davetlioku.close();
    char evethayir;
    while (bulundu) {
        cout << "Bu davetliyi silmek istediğinizden emin misiniz? (E/H) ";
        evethayir = _getche();
        if (evethayir == 'E') {
            degisti = true; bulundu = true; break;
        }
        else if (evethayir == 'H') {
            cout << endl; bulundu = false; break;
        }
        else cout << "Lütfen E ya da H giriniz." << endl;
    }
    ifstream eskidosya("Davetliler.txt");
    ofstream yenidosya("temp.txt");
    string satir2;
    bool guncellendi = false;
    while (bulundu == true) {

        while (getline(eskidosya, satir2)) {

            if (!guncellendi && (satir2.find(isimsoyisim) != string::npos)) {

                getline(eskidosya, satir2);
                getline(eskidosya, satir2);
                getline(eskidosya, satir2);
            }
            else {
                yenidosya << satir2 << endl;
            }
        }

        eskidosya.close();
        yenidosya.close();
        remove("Davetliler.txt");
        rename("temp.txt", "Davetliler.txt");
        bulundu = false;
    }
    if (degisti == true) {
        cout << endl << endl << "Masa düzeni değişti, lütfen tekrardan ikramları giriniz." << endl;
        masaveikramlar();
    }
}

class Dugun { // dugunler.txt de yazılıcak olan düğün ile ilgili bilgiler
    ofstream dugundosya;
public:

    string DugunNo;
    string Tarih;
    string Saat;
    string Salonno;
    double kisisayisi = 200;
    string sanatciismi;
    double sanatciucreti;

    Dugun() {

        cout << "Düğün numarası nedir? "; getline(cin >> ws, DugunNo);
        cout << endl << "Salon numarası nedir? "; getline(cin >> ws, Salonno);
        cout << endl << "Düğün tarihi nedir? "; getline(cin >> ws, Tarih);
        cout << endl << "Düğün Saati nedir? "; getline(cin >> ws, Saat);
        cout << endl << "Düğüne gelicek sanatçı ismi nedir? "; getline(cin >> ws, sanatciismi);
        cout << endl << "Düğüne gelicek sanatçı ücreti ne kadardır? "; cin >> sanatciucreti;
        cout << "Düğün bilgileri başarıyla değiştirildi." << endl;

        dugundosya.open("Dugunler.txt");
        ofstream gozukmeyendosya("gozukmeyen.txt");
        dugundosya << "Düğün numarası: " << DugunNo << endl;
        dugundosya << "Salon numarası: " << Salonno << endl;
        dugundosya << "Düğün tarihi: " << Tarih << endl;
        dugundosya << "Düğün saati: " << Saat << endl;
        dugundosya << "Düğündeki sanatçı: " << sanatciismi << endl;
        gozukmeyendosya << sanatciucreti << endl;
        gozukmeyendosya.close();
        dugundosya.close();
    }

};

class Davetliler {
    ofstream davetli;
public:

    Davetliler(int kisisayisi) { //eğer seçim 2 ise parametreli davetliler kurucu fonksiyonuna yani buraya geliyor, burda da davetliler.txt yi baştan oluşturma ister ise kullanıcı ona göre kodlanmış şekilde

        string* isim = new string[kisisayisi];
        string* soyisim = new string[kisisayisi];
        string* yakinlik = new string[kisisayisi];
        string* telno = new string[kisisayisi];
        string* gelindamat = new string[kisisayisi];
        davetli.open("Davetliler.txt");
        for (int i = 0; i < kisisayisi; i++)
        {
            cout << i + 1 << ". Kişinin ismi nedir? ";  cin >> isim[i];
            cout << i + 1 << ". Kişinin soy ismi nedir? "; cin >> soyisim[i];
            cout << i + 1 << ". Kişinin yakınlığı nedir? "; cin >> yakinlik[i];
            cout << i + 1 << ". Kişinin telefon numarası nedir? "; cin >> telno[i];
            cout << i + 1 << ". Kişi damat tarafından mı, gelin tarafından mı? (Damat/Gelin) "; cin >> gelindamat[i];
            davetli << "Kişinin ismi ve soy ismi: " << isim[i] << " " << soyisim[i] << endl;
            davetli << "Kişinin yakınlığı : " << yakinlik[i] << endl;
            davetli << "Kişinin telefon numarası : " << telno[i] << endl;
            davetli << "Kişi gelin tarafı mı damat tarafı mı : " << gelindamat[i] << endl;
        }
        davetli.close();
        cout << "Dosya yazılımı başarıyla tamamlandı." << endl;
        cout << "Lütfen masa düzenini ayarlayınız." << endl;
        delete[] isim;
        delete[] soyisim;
        delete[] yakinlik;
        delete[] telno;
        delete[] gelindamat;
        masaveikramlar();
    }
    Davetliler() { // seçim 3 ise parametresiz kurucu fonksiyona gelinmiş, davetli bilgisi görüntüleme ve istenirse değiştirme üzerine kodlanmış
        cout << "Bilgisini görmek istediğiniz davetlinin ismini ve soy ismini giriniz: "; string isimsoyisim; getline(cin >> ws, isimsoyisim);
        ifstream davetlioku("Davetliler.txt");
        string satir;
        bool bulundu = false;
        while (getline(davetlioku, satir)) {
            if (satir.find(isimsoyisim) != string::npos) {

                cout << satir << endl;
                string yakinlik, tel, gelindamat;
                getline(davetlioku, yakinlik);
                getline(davetlioku, tel);
                getline(davetlioku, gelindamat);
                cout << yakinlik << endl;
                cout << tel << endl;
                cout << gelindamat << endl;
                bulundu = true;
                break;
            }
        }
        if (bulundu == false) {
            cout << "Davetli bulunamadı. ";
        }
        davetlioku.close();

        while (bulundu) {
            cout << "Davetli bilgisi değiştirmek ister misiniz? (E/H) ";
            char evethayir = _getche(); cout << endl;
            if (evethayir == 'E') {
                bulundu = true; break;
            }
            else if (evethayir == 'H') {
                bulundu = false; break;
            }
            else cout << "Lütfen E ya da H giriniz." << endl;
        }
        int secim2;
        string yeniisim;
        string yeniyakinlik;
        string yenitelno;
        string yenigelindamat;
        bool isimguncellendi = false;
        bool yakinlikguncellendi = false;
        bool telnoguncellendi = false;
        bool gelindamatguncellendi = false;
        while (bulundu == true) {
            do
            {
                cout << endl << "1) Davetli isim/soy isim değiştirme " << endl;
                cout << "2) Davetli yakınlığı değiştirme " << endl;
                cout << "3) Davetli telefon numarası değiştirme " << endl;
                cout << "4) Gelin/Damat yakınlığını değiştirme" << endl;
                cout << "5) Değişiklik yapmak istemiyorum ";
                cin >> secim2;
            } while (secim2 != 1 && secim2 != 2 && secim2 != 3 && secim2 != 4 && secim2 != 5);
            if (secim2 == 1) { cout << "Kişinin ismi nedir? ";  getline(cin >> ws, yeniisim); isimguncellendi = true; }
            if (secim2 == 2) { cout << "Kişinin yakınlığı nedir? "; getline(cin >> ws, yeniyakinlik); yakinlikguncellendi = true; }
            if (secim2 == 3) { cout << "Kişinin telefon numarası nedir? "; getline(cin >> ws, yenitelno); telnoguncellendi = true; }
            if (secim2 == 4) { cout << "Kişi gelin tarafından mı damat tarafından mı? (Damat/Gelin) "; getline(cin >> ws, yenigelindamat); gelindamatguncellendi = true; }
            if (secim2 == 5) { break; }
        }
        while (bulundu == true) {
            ifstream eskidosya("Davetliler.txt");
            ofstream yenidosya("temp.txt");
            string satir2;
            bool guncellendi = false;

            while (getline(eskidosya, satir2)) {

                if (!guncellendi && (satir2.find(isimsoyisim) != string::npos)) {

                    if (isimguncellendi == true) { yenidosya << "Kişinin ismi ve soy ismi: " << yeniisim << endl; }
                    else yenidosya << satir2 << endl;
                    getline(eskidosya, satir2);
                    if (yakinlikguncellendi == true) { yenidosya << "Kişinin yakinligi: " << yeniyakinlik << endl; }
                    else yenidosya << satir2 << endl;
                    getline(eskidosya, satir2);
                    if (telnoguncellendi == true) {
                        yenidosya << "Kişinin telefon numarasi: " << yenitelno << endl;
                    }
                    else yenidosya << satir2 << endl;
                    getline(eskidosya, satir2);
                    if (gelindamatguncellendi == true) {
                        yenidosya << "Kişi gelin tarafı mı damat tarafı mı : " << yenigelindamat << endl;
                    }
                    else yenidosya << satir2 << endl;

                }
                else {
                    yenidosya << satir2 << endl;
                }
            }

            eskidosya.close();
            yenidosya.close();
            remove("Davetliler.txt");
            rename("temp.txt", "Davetliler.txt");
            bulundu = false;
        }
    }
};

int main() //başta bir seçim verilmiş, ve o seçime göre ilgili fonksiyon veya sınıf kurucu fonksiyonuna götürülmüş
{
    bool programdevamediyor = true;
    do {
        setlocale(LC_ALL, "Turkish");
        int kisisayisi;
        int secim;
        do
        {
            cout << endl << "Ne yapmak istiyorsunuz ? " << endl;
            cout << "1) Düğün bilgilerini değiştirme " << endl;
            cout << "2) Davetliler dosyasını düzenleme " << endl;
            cout << "3) Davetli bilgisini görme/düzenleme " << endl;
            cout << "4) Programı Sonlandır. " << endl;
            cin >> secim;
        } while (secim != 1 && secim != 2 && secim != 3 && secim != 4);

        if (secim == 1) {
            Dugun dugun;
        }
        else if (secim == 2) {
            int secim;
            do
            {
                cout << "1) Davetli dosyasını baştan oluşturma " << endl;
                cout << "2) Davetli ekleme " << endl;
                cout << "3) Davetli çıkarma " << endl;
                cin >> secim;
            } while (secim != 1 && secim != 2 && secim != 3);
            if (secim == 1) {
                cout << "Kaç kişi düğüne gelicektir? (Gelin ve damat hariç herkes) "; cin >> kisisayisi;
                Davetliler davetliler(kisisayisi);
            }
            else if (secim == 2) {

                listeekleyici();
            }
            else if (secim == 3) {

                listecikartici();
            }
        }
        else if (secim == 3) {
            Davetliler davetliler;
        }
        else if (secim == 4) {
            programdevamediyor = false;
        }
    } while (programdevamediyor == true);
    return 0;

}

void ekonomi() { // ekonomi asıl determine olan yer, masalar.txt den veri okuyup ona göre sayıları belirlenmiş ve sabit ucretler ile çarpılarak Ucret.txt dosyasına yazdırılmış
    ifstream ekonomiokuma("Masalar.txt");
    string satir;
    double toplamucret = 0;
    string sabitkisimyemek = "Masaya ikram edilecek yemekler: ";
    string sabitkisimaksesuar = "Masada bulunan aksesuarlar: ";
    string parcayemek;
    string parcaaksesuar;
    size_t uzunlukyemek = sabitkisimyemek.length() + 3;
    size_t uzunlukaksesuar = sabitkisimaksesuar.length() + 3;
    int nohutsayisi, sarmasayisi, koftesayisi, pilavsayisi, ciceksayisi, mumsayisi, vazosayisi, nohutucreti, sarmaucreti, kofteucreti, pilavucreti, cicekucreti, mumucreti, vazoucreti;
    nohutsayisi = sarmasayisi = koftesayisi = pilavsayisi = ciceksayisi = mumsayisi = vazosayisi = 0;
    nohutucreti = 100, sarmaucreti = 150, kofteucreti = 200, pilavucreti = 75, cicekucreti = 125, mumucreti = 10.5, vazoucreti = 30.25;
    while (getline(ekonomiokuma, satir)) {

        if (satir.find(sabitkisimyemek) != string::npos) {
            satir = satir.substr(uzunlukyemek);
            if (satir.find("yoktur.") != string::npos) {
                continue;
            }
            else {
                stringstream ss(satir);
                while (getline(ss, parcayemek, ',')) {
                    stringstream ss2(parcayemek);
                    int adet;
                    string yemek;
                    ss2 >> adet >> yemek;
                    if (yemek.find("Nohut") != string::npos) nohutsayisi += adet;
                    else if (yemek.find("Sarma") != string::npos) sarmasayisi += adet;
                    else if (yemek.find("Kofte") != string::npos) koftesayisi += adet;
                    else if (yemek.find("Pilav") != string::npos) pilavsayisi += adet;
                }
            }
        }
        if (satir.find(sabitkisimaksesuar) != string::npos) {
            satir = satir.substr(uzunlukaksesuar);
            if (satir.find("yoktur.") != string::npos) {
                continue;
            }
            else {
                stringstream ss(satir);

                while (getline(ss, parcaaksesuar, ',')) {
                    stringstream ss2(parcaaksesuar);
                    int adet;
                    string aksesuar;
                    ss2 >> adet >> aksesuar;
                    if (aksesuar.find("Cicek") != string::npos) ciceksayisi += adet;
                    else if (aksesuar.find("Mum") != string::npos) mumsayisi += adet;
                    else if (aksesuar.find("Vazo") != string::npos) vazosayisi += adet;
                }
            }
        }
    }
    ekonomiokuma.close();
    ifstream sanatciucretiokuma("gozukmeyen.txt");
    ofstream ucretyazma("Ucret.txt");
    string sanatciucretistring;
    double sanatciucreti = 0;
    if (getline(sanatciucretiokuma, sanatciucretistring) && !sanatciucretistring.empty()) {
        sanatciucreti = stod(sanatciucretistring);
    }
    sanatciucretiokuma.close();
    toplamucret = nohutsayisi * nohutucreti + sarmasayisi * sarmaucreti + koftesayisi * kofteucreti + pilavsayisi * pilavucreti + ciceksayisi * cicekucreti + mumsayisi * mumucreti + vazosayisi * vazoucreti + sanatciucreti;
    ucretyazma << "Masa yemek ucretleri:" << endl << "------------------------------------\n" << "Nohut: (adet " << nohutucreti << "tl) " << nohutsayisi << " * " << nohutucreti << " = " << nohutsayisi * nohutucreti << endl << "Sarma: (adet " << sarmaucreti << "tl) " << sarmasayisi << " * " << sarmaucreti << " = " << sarmasayisi * sarmaucreti << endl << "Kofte: (adet " << kofteucreti << "tl) " << koftesayisi << " * " << kofteucreti << " = " << koftesayisi * kofteucreti << endl << "Pilav: (adet " << pilavucreti << "tl) " << pilavsayisi << " * " << pilavucreti << " = " << pilavsayisi * pilavucreti << endl;
    ucretyazma << "Masa aksesuar ucretleri:" << endl << "------------------------------------\n" << "Cicek: (adet " << cicekucreti << "tl) " << ciceksayisi << " * " << cicekucreti << " = " << ciceksayisi * cicekucreti << endl << "Mum: (adet " << mumucreti << "tl) " << mumsayisi << " * " << mumucreti << " = " << mumsayisi * mumucreti << endl << "Vazo: (adet " << vazoucreti << "tl) " << vazosayisi << " * " << vazoucreti << " = " << vazosayisi * vazoucreti << endl;
    ucretyazma << "Sanatçı ucreti: " << sanatciucreti << endl << "------------------------------------\n";
    ucretyazma << "Toplam ucret: " << toplamucret << endl << "------------------------------------\n";
    cout << endl << "Başarıyla Ucret.txt dosyası güncellendi." << endl;
}
