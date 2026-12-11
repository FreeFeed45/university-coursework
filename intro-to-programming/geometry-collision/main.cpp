#include <iostream>
#include <clocale>
#include <cmath>
using namespace std;


class n2b { //n2b sınıfı, içindeki n3b ye gidicek olan x1 y1, sonraki hesaplamalarda kullanılacak polar ve radyan değişkenleri, kurucu fonksiyon ile x1 y1 değerleri verilmiş, +operator u tanımlanmış
public:
    double x1;
    double y1;
    double polar;
    double rad;
    n2b(int x, int y) : x1(x), y1(y) {}
    n2b operator+(n2b smth) {
        return n2b(x1 + smth.x1, y1 + smth.y1);
    }
};

class n3b : public n2b { //n2b den türetilmiş, kurucu ile x1 y1 z1 değerleri verilmiş, +operator tanımlatılmış
public:
    int z1;

    n3b(int x, int y, int z) : n2b(x, y), z1(z) {
    }
    n3b operator+(n3b smth) {
        return n3b(x1 + smth.x1, y1 + smth.y1, z1 + smth.z1);
    }
};

class geo3d { //n3b kullanılan geo3d sınıfı, kurucu ile değerler verilmiş

public:
    n3b main;
    geo3d(int x, int y, int z) : main(x, y, z) {}

};



class geo2d { //n2b kullanılan geo2d sınıfı, kurucu ile değerler verilmiş

public:
    n2b main;
    geo2d(int x, int y) : main(x, y) {}
};

class sphere : public geo3d { //kürenin yarıçapı sabit 5 alınarak, 3 boyutlu merkez noktası (x,y,z) değişken olucak şekilde sphere sınıfı oluşturulmuş, geo3d den türetilmiş
public:
    int r;
    sphere(int merkezx, int merkezy, int merkezz) : geo3d(merkezx, merkezy, merkezz) { r = 5; }
};

class cylinder : public geo3d { // silindir yarıçapı 2 ve yüksekliği 4 olarak sabitlenmiş, x y ve z koordinatları kurucu iled eğerler almış
public:
    int r;
    int h;
    cylinder(int x, int y, int z) : geo3d(x, y, z) { r = 2; h = 4; }
};

class square : public geo2d { //kare 4 x ve 4 y değerleri kurucu ile değerlendirilmiş, x ve y değerleri arasında sabit sayılar verilmiş
public:
    int x2;
    int y2;
    int x3;
    int y3;
    int x4;
    int y4;
    square(int x, int y) : geo2d(x, y), x2(main.x1 + 5), y2(main.y1 + 5), x3(main.x1), y3(main.y1 + 5), x4(main.x1 + 5), y4(main.y1) {

    }

};

class rectangle : public geo2d { //dikdörtgen tam olarak kare ile aynı olmak üzere sabit sayılar, 4 koordinat, kurucu fonksiyon değerleri verilmiş
public:
    int x2;
    int y2;
    int x3;
    int y3;
    int x4;
    int y4;
    rectangle(int x, int y) : geo2d(x, y), x2(main.x1 - 5), y2(main.y1 + 10), x3(main.x1), y3(main.y1 + 10), x4(main.x1 - 5), y4(main.y1) {


    }

    int xx() { return main.x1; }
};

class circle : public geo2d { //çember yarıçapı 3 olarak sabit verilmiş ve merkez noktası kurucu ile değerlendirilmiş
public:
    int r;
    circle(int merkezx, int merkezy) : geo2d(merkezx, merkezy) { r = 3; }

};


class collision { // içlerindeki hesaplamalar 2 cismin çarpışmasını sağlayacak koşulda ayarlanmış çarpışma sınıfı, her cisim için 1 tane olmak üzere 5 fonksiyon tanımlanmış, hepsi bool değer (doğru/yanlış) döndürecek şekilde ayarlanmış.
public:

    static bool squarecollision(int squx11, int squx12, int squx13, int squx14, int squy11, int squy12, int squy13, int squy14, int squx21, int squx22, int squx23, int squx24, int squy21, int squy22, int squy23, int squy24) {
        bool squarecollisionbool = (squx12 <= squx23 || squx13 >= squx22 || squy13 <= squy24 || squy14 >= squy23);
        return !squarecollisionbool;
    }
    static bool rectanglecollision(int rectx11, int rectx12, int rectx13, int rectx14, int recty11, int recty12, int recty13, int recty14, int rectx21, int rectx22, int rectx23, int rectx24, int recty21, int recty22, int recty23, int recty24) {
        bool rectanglecollisionbool = (rectx12 <= rectx23 || rectx13 >= rectx22 || recty13 <= recty24 || recty14 >= recty23);
        return !rectanglecollisionbool;
    }
    static bool circlecollision(int circ1x, int circ1y, int circ2x, int circ2y) {
        double dx = circ2x - circ1x;
        double dy = circ2y - circ1y;

        double distance = sqrt(dx * dx + dy * dy);

        return (distance <= 6); //2 yarıçapın toplamı
    }
    static bool spherecollision(int sphx11, int sphy11, int sphz11, int sphx21, int sphy21, int sphz21)
    {
        double dx = sphx11 - sphx21;
        double dy = sphy11 - sphy21;
        double dz = sphz11 - sphz21;

        double distance = sqrt(dx * dx + dy * dy + dz * dz);

        return (distance <= 10); // 2 yarıçap toplamı
    }
    static bool cylindercollision(int cycx1, int cycy1, int cycz1, int cycx2, int cycy2, int cycz2) {

        double dx = cycx1 - cycx2;
        double dz = cycz1 - cycz2;

        double horizontaldistance = sqrt(dx * dx + dz * dz);

        bool circleoverlapping = (horizontaldistance <= 4); //2 yarıçap
        bool heightoverlapping = (cycy1 <= cycy2 + 4) && (cycy2 <= cycy1 + 4); // 4 = height, yükseklik

        return circleoverlapping && heightoverlapping; // hem yatayda hem yükseklikte çakışma varsa çarpışma vardır

    }

};

class positionconverter { //polara dönüştürme sınıfı, 4 tane istenildiği gibi polardan 2 boyuta ve 3 boyuttan silindire, silindirden 3 boyuta dönüştürme fonksiyonlarını içeriyor 2 fonksiyon void olarak tanımlanmış yani bir değer döndürmüyor ama değişken & ile adrese dayalı tanımlama olduğu için direkt değişkeni değiştiriyor

public:

    static void K2btoK2bpolar(n2b& xy) {
        xy.polar = sqrt(xy.x1 * xy.x1 + xy.y1 * xy.y1);
        xy.rad = atan2(xy.y1, xy.x1);
    }

    static void K2bpolartoK2bk(n2b& xy) {
        xy.x1 = xy.polar * cos(xy.rad);
        xy.y1 = xy.polar * sin(xy.rad);
    }

    static cylinder K3BtoK3bsilindir(n3b xy) {
        cylinder cylexamp(xy.x1, xy.y1, xy.z1);
        return cylexamp;
    }

    static n3b K3bsilindirtoK3B(cylinder xy) {
        n3b cylexamp(xy.main.x1, xy.main.y1, xy.main.z1);
        return cylexamp;
    }


}convert;

//globalde birkaç örnek sınıf değişkenleri tanımlanmış
square squ1(5, 7);
square squ2(-2, 3);
rectangle rect1(2, 7);
rectangle rect2(3, 15);
circle cir1(5, 2);
circle cir2(5, 7);
sphere sph1(-2, 3, -1);
sphere sph2(2, 4, 1);
cylinder cyl1(1, 7, 5);
cylinder cyl2(3, 4, 2);
square forconvertexample(0, 0);

int main() {
    //main fonksiyonunda önce çarpışma tespiti yapılmış yukardaki global değişkenlerin, parametreler verilmiş, bool değerine göre çarpışıyor/çarpışmıyor demiş, aşağısında örnek olarak polar/radyan a dönüştürme yapılmış, aşağısında ise silindir/k3b dönüşümleri yapılmış
    setlocale(LC_ALL, "Turkish");
    collision coll;
    if (coll.squarecollision(squ1.main.x1, squ1.x2, squ1.x3, squ1.x4, squ1.main.y1, squ1.y2, squ1.y3, squ1.y4, squ2.main.x1, squ2.x2, squ2.x3, squ2.x4, squ2.main.y1, squ2.y2, squ2.y3, squ2.y4)) cout << "Kareler çarpışıyor\n";
    else cout << "Kareler carpismiyor\n";
    if (coll.rectanglecollision(rect1.main.x1, rect1.x2, rect1.x3, rect1.x4, rect1.main.y1, rect1.y2, rect1.y3, rect1.y4, rect2.main.x1, rect2.x2, rect2.x3, rect2.x4, rect2.main.y1, rect2.y2, rect2.y3, rect2.y4)) cout << "Dikdortgenler çarpışıyor\n";
    else cout << "Dikdortgenler carpismiyor\n";
    if (coll.circlecollision(cir1.main.x1, cir1.main.y1, cir2.main.x1, cir2.main.y1)) cout << "Cemberler carpisiyor\n";
    else cout << "Cemberler carpismiyor\n";
    if (coll.spherecollision(sph1.main.x1, sph1.main.y1, sph1.main.z1, sph2.main.x1, sph2.main.y1, sph2.main.z1)) cout << "Kureler carpisiyor\n";
    else cout << "Kureler carpismiyor\n";
    if (coll.cylindercollision(cyl1.main.x1, cyl1.main.y1, cyl1.main.z1, cyl2.main.x1, cyl2.main.y1, cyl2.main.z1)) cout << "Silindirler carpisiyor\n\n";
    else cout << "Silindirler carpismiyor\n\n";

    forconvertexample.main.polar = 5;
    forconvertexample.main.rad = 0.927295;

    convert.K2bpolartoK2bk(forconvertexample.main);

    cout << forconvertexample.main.x1 << " " << forconvertexample.main.y1 << endl;

    convert.K2btoK2bpolar(squ1.main);

    cout << squ1.main.polar << " " << squ1.main.rad << endl;

    n3b cylindermaker(5, 2, 7);
    cout << "Donusen silindirin koordinatlari: " << convert.K3BtoK3bsilindir(cylindermaker).main.x1 << " " << convert.K3BtoK3bsilindir(cylindermaker).main.y1 << " " << convert.K3BtoK3bsilindir(cylindermaker).main.z1;
    cout << "\nYaricapi, ve yuksekligi: " << convert.K3BtoK3bsilindir(cylindermaker).r << " " << convert.K3BtoK3bsilindir(cylindermaker).h << endl;


    cout << "Donusen n3b'nin koordinatlari: " << convert.K3bsilindirtoK3B(cyl1).x1 << " " << convert.K3bsilindirtoK3B(cyl1).y1 << " " << convert.K3bsilindirtoK3B(cyl1).z1;

    return 0;
}
