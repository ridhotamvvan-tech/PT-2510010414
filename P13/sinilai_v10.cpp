// SiNilai v1.0: Versi ini menggabungkan 4 array terpisah dari v0.8 jadi satu array struct Mahasiswa.
// Bagian main, struct, deklarasi fungsi, fungsi lama, cetakBaris, dan tukarMahasiswa sudah beres.
// Tinggal lengkapi bagian TODO 1-7 dengan menyalin fungsi dari v0.8 lalu ubah array lamanya
// jadi format daftar[i].field. Materi Pertemuan 13 Pemrograman Terstruktur.
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;
const double BOBOT_KEHADIRAN = 0.10;
const double BOBOT_MINGGUAN = 0.45;
const double BOBOT_UTS = 0.25;
const double BOBOT_UAS = 0.20;

// Satu paket data untuk tiap mahasiswa, pengganti 4 array terpisah di v0.8.
struct Mahasiswa
{
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

// Fungsi-fungsi lama dari v0.7 dan v0.8 (tidak ada perubahan)
int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string &nama, string &npm, double &kehadiran, double &mingguan, double &uts, double &uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void perbaruiPenghitung(char awal, int &a, int &b, int &c, int &d, int &e);
void cetakSebaran(int a, int b, int c, int d, int e);

// Fungsi baru di v1.0 yang pakai data struct Mahasiswa
Mahasiswa bacaMahasiswa();
void cetakBaris(Mahasiswa m);
double rerataKelas(const Mahasiswa daftar[], int jumlah);
int hitungLulus(const Mahasiswa daftar[], int jumlah);
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah);
void tukarMahasiswa(Mahasiswa &a, Mahasiswa &b);
void urutkanMenurun(Mahasiswa daftar[], int jumlah);
void cetakPeringkat(const Mahasiswa daftar[], int jumlah);
void hitungSebaran(const Mahasiswa daftar[], int jumlah, int &a, int &b, int &c, int &d, int &e);

int main()
{
    cout << "=== SiNilai v1.0 ===\n";
    int jumlah_mahasiswa = bacaJumlah();
    cout << fixed << setprecision(2);

    Mahasiswa daftar[MAKS];

    for (int i = 0; i < jumlah_mahasiswa; i++)
    {
        cout << "\n--- Input data mahasiswa ke-" << i + 1 << " dari " << jumlah_mahasiswa << " ---\n";
        daftar[i] = bacaMahasiswa();
        cetakBaris(daftar[i]);
    }

    urutkanMenurun(daftar, jumlah_mahasiswa);
    cetakPeringkat(daftar, jumlah_mahasiswa);

    int jumlah_lulus = hitungLulus(daftar, jumlah_mahasiswa);
    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;
    hitungSebaran(daftar, jumlah_mahasiswa, jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    cout << "\n=== Ringkasan Nilai Kelas ===\n";
    cout << "Total mahasiswa  : " << jumlah_mahasiswa << "\n";
    cout << "Yang lulus       : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : " << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : " << rerataKelas(daftar, jumlah_mahasiswa) << "\n";
    cout << "Nilai tertinggi  : " << daftar[0].nama << " (" << daftar[0].nilai_akhir << ")\n";
    cetakSebaran(jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    return 0;
}

// ---------- Kumpulan fungsi lama (v0.7 & v0.8) ----------

// Minta user isi jumlah mahasiswa (1 sampai MAKS) sampai benar, lalu bersihkan sisa enter.
int bacaJumlah()
{
    int jumlah = 0;
    cout << "Masukkan jumlah mahasiswa (1 - " << MAKS << "): ";
    cin >> jumlah;
    while (cin.fail() || jumlah < 1 || jumlah > MAKS)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Isi pakai angka bulat 1 sampai " << MAKS << " ya. Coba lagi: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');
    return jumlah;
}

string bacaNama()
{
    string nama;
    bool sah = false;
    do
    {
        cout << "Nama      : ";
        getline(cin, nama);
        int panjang = nama.length();
        bool ada_huruf = false;
        bool ada_angka = false;
        for (int k = 0; k < panjang; k++)
        {
            if (nama[k] != ' ')
            {
                ada_huruf = true;
            }
            if (isdigit(nama[k]))
            {
                ada_angka = true;
            }
        }
        if (!ada_huruf)
        {
            cout << "Nama nggak boleh kosong.\n";
        }
        else if (ada_angka)
        {
            cout << "Nama nggak boleh ada angkanya.\n";
        }
        else
        {
            sah = true;
        }
    } while (!sah);

    int panjang = nama.length();
    bool awal_kata = true;
    for (int k = 0; k < panjang; k++)
    {
        if (nama[k] == ' ')
        {
            awal_kata = true;
        }
        else if (awal_kata)
        {
            nama[k] = toupper(nama[k]);
            awal_kata = false;
        }
        else
        {
            nama[k] = tolower(nama[k]);
        }
    }
    return nama;
}

double bacaKomponen(string label)
{
    double nilai = 0;
    cout << label << ": ";
    cin >> nilai;
    while (cin.fail() || nilai < 0 || nilai > 100)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Nilai harus di antara 0 sampai 100. Ulangi " << label << ": ";
        cin >> nilai;
    }
    return nilai;
}

void bacaData(string &nama, string &npm, double &kehadiran, double &mingguan, double &uts, double &uas)
{
    nama = bacaNama();
    cout << "NPM       : ";
    getline(cin, npm);
    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");
    cin.ignore(1000, '\n');
}

double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas)
{
    return kehadiran * BOBOT_KEHADIRAN + mingguan * BOBOT_MINGGUAN + uts * BOBOT_UTS + uas * BOBOT_UAS;
}

string hurufMutu(double nilai_akhir)
{
    if (nilai_akhir >= 80)
    {
        return "A";
    }
    else if (nilai_akhir >= 75)
    {
        return "B+";
    }
    else if (nilai_akhir >= 70)
    {
        return "B";
    }
    else if (nilai_akhir >= 65)
    {
        return "C+";
    }
    else if (nilai_akhir >= 60)
    {
        return "C";
    }
    else if (nilai_akhir >= 40)
    {
        return "D";
    }
    return "E";
}

void perbaruiPenghitung(char awal, int &a, int &b, int &c, int &d, int &e)
{
    switch (awal)
    {
    case 'A':
        a++;
        break;
    case 'B':
        b++;
        break;
    case 'C':
        c++;
        break;
    case 'D':
        d++;
        break;
    default:
        e++;
    }
}

void cetakSebaran(int a, int b, int c, int d, int e)
{
    cout << "\nJumlah tiap nilai huruf:\n";
    for (char huruf = 'A'; huruf <= 'E'; huruf++)
    {
        int banyak = 0;
        if (huruf == 'A')
        {
            banyak = a;
        }
        else if (huruf == 'B')
        {
            banyak = b;
        }
        else if (huruf == 'C')
        {
            banyak = c;
        }
        else if (huruf == 'D')
        {
            banyak = d;
        }
        else
        {
            banyak = e;
        }
        cout << huruf << " | ";
        for (int j = 1; j <= banyak; j++)
        {
            cout << "#";
        }
        cout << " " << banyak << "\n";
    }
}

// ---------- Kumpulan fungsi baru (v1.0) ----------

// Ambil data lengkap satu mahasiswa, lalu balikin sebagai satu paket struct.
Mahasiswa bacaMahasiswa()
{
    Mahasiswa m = {};
    double hadir, mingguan, uts, uas;

    bacaData(m.nama, m.npm, hadir, mingguan, uts, uas);

    m.nilai_akhir = hitungNilaiAkhir(hadir, mingguan, uts, uas);
    m.huruf = hurufMutu(m.nilai_akhir);

    return m;
}

void cetakBaris(Mahasiswa m)
{
    cout << "  " << left << setw(20) << m.nama << right << setw(7) << m.nilai_akhir
         << "  " << left << setw(3) << m.huruf;
    if (m.nilai_akhir >= 60)
    {
        cout << "Lulus\n";
    }
    else
    {
        cout << "Belum lulus\n";
    }
}

double rerataKelas(const Mahasiswa daftar[], int jumlah)
{
    double totalNilai = 0;

    for (int i = 0; i < jumlah; i++)
    {
        totalNilai += daftar[i].nilai_akhir;
    }

    return totalNilai / jumlah;
}

int hitungLulus(const Mahasiswa daftar[], int jumlah)
{
    int totalLulus = 0;

    for (int i = 0; i < jumlah; i++)
    {
        if (daftar[i].nilai_akhir >= 60)
        {
            totalLulus++;
        }
    }

    return totalLulus;
}

int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah)
{
    int posisiJuara = mulai;

    for (int i = mulai + 1; i < jumlah; i++)
    {
        if (daftar[i].nilai_akhir > daftar[posisiJuara].nilai_akhir)
        {
            posisiJuara = i;
        }
    }

    return posisiJuara;
}

void tukarMahasiswa(Mahasiswa &a, Mahasiswa &b)
{
    Mahasiswa titip = a;
    a = b;
    b = titip;
}

void urutkanMenurun(Mahasiswa daftar[], int jumlah)
{
    for (int i = 0; i < jumlah - 1; i++)
    {
        int posisiTerbesar = indeksTertinggi(daftar, i, jumlah);

        if (posisiTerbesar != i)
        {
            tukarMahasiswa(daftar[i], daftar[posisiTerbesar]);
        }
    }
}

void cetakPeringkat(const Mahasiswa daftar[], int jumlah)
{
    cout << "\n=== Daftar Peringkat Mahasiswa ===\n";

    cout << left << setw(6) << "Rank"
         << setw(20) << "Nama"
         << setw(15) << "NPM"
         << right << setw(10) << "Nilai"
         << "  " << left << setw(11) << "Huruf"
         << "Status\n";

    for (int i = 0; i < jumlah; i++)
    {
        cout << left << setw(6) << i + 1
             << setw(20) << daftar[i].nama
             << setw(15) << daftar[i].npm
             << right << setw(10) << daftar[i].nilai_akhir
             << "  " << left << setw(11) << daftar[i].huruf;

        if (daftar[i].nilai_akhir >= 60)
        {
            cout << "Lulus\n";
        }
        else
        {
            cout << "Belum lulus\n";
        }
    }
}

void hitungSebaran(const Mahasiswa daftar[], int jumlah, int &a, int &b, int &c, int &d, int &e)
{
    for (int i = 0; i < jumlah; i++)
    {
        perbaruiPenghitung(daftar[i].huruf[0], a, b, c, d, e);
    }
}