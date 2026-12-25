#include <string>
#include <ctime>

using namespace std;

const int MAKS_KENDARAAN = 500;
const int MAKS_TRANSAKSI = 500;

string nopolParkir[MAKS_KENDARAAN];
string kodeTiketParkir[MAKS_KENDARAAN];
int jenisParkir[MAKS_KENDARAAN];
long long tarifKunciParkir[MAKS_KENDARAAN];
time_t waktuMasukParkir[MAKS_KENDARAAN];
bool statusParkirAktif[MAKS_KENDARAAN];
bool statusParkirLunas[MAKS_KENDARAAN];
int jumlahDataKendaraan = 0;
int nomorTiketBerikutnya = 1;

string transaksiNopol[MAKS_TRANSAKSI];
string transaksiKodeTiket[MAKS_TRANSAKSI];
time_t transaksiWaktuMasuk[MAKS_TRANSAKSI];
int transaksiJenis[MAKS_TRANSAKSI];
long long transaksiTarifPerJam[MAKS_TRANSAKSI];
long long transaksiBiayaParkir[MAKS_TRANSAKSI];
long long transaksiDendaKarcis[MAKS_TRANSAKSI];
long long transaksiTotal[MAKS_TRANSAKSI];
bool transaksiKarcisHilang[MAKS_TRANSAKSI];
time_t transaksiWaktuKeluar[MAKS_TRANSAKSI];
int jumlahDataTransaksi = 0;

long long tarifMotor = 2000;
long long tarifMobil = 5000;
long long dendaKarcisHilang = 5000;
string passwordAdmin = "admin123";
long long offsetWaktuSimulasiDetik = 0;
