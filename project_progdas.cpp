#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>  // Untuk menulis ke file
#include <sstream>  // Untuk memisahkan string input
using namespace std;

// Definisi kelas untuk Kategori
class Kategori {
public:
    int id;
    string namaKategori;

    Kategori(int id, string namaKategori)
        : id(id), namaKategori(namaKategori) {}
};

// Definisi kelas untuk Produk
class Produk {
public:
    int id;
    string nama;
    double hargaJual;
    int stok;
    int kategori_id;  // Menyimpan ID kategori
    string satuan;    // Menyimpan satuan produk, misalnya "kg", "buah", dll.

    Produk(int id, string nama, double hargaJual, int stok, int kategori_id, string satuan)
        : id(id), nama(nama), hargaJual(hargaJual), stok(stok), kategori_id(kategori_id), satuan(satuan) {}
};

// Definisi kelas untuk Supplier
class Supplier {
public:
    int id;
    string nama;
    string telepon;
    string alamat;

    Supplier(int id, string nama, string telepon, string alamat)
        : id(id), nama(nama), telepon(telepon), alamat(alamat) {}
};

// Definisi kelas untuk Relasi Supplier-Produk
class SupplierProduk {
public:
    int produkId;
    int supplierId;
    int jumlahMasuk;
    double hargaBeli;
    string tanggalMasuk;
    string jamMasuk;

    SupplierProduk(int produkId, int supplierId, int jumlahMasuk, double hargaBeli, string tanggalMasuk, string jamMasuk)
        : produkId(produkId), supplierId(supplierId), jumlahMasuk(jumlahMasuk), hargaBeli(hargaBeli), tanggalMasuk(tanggalMasuk), jamMasuk(jamMasuk) {}
};

// Definisi kelas untuk Pegawai
class Pegawai {
public:
    int id;
    string nama;
    string alamat;
    string telepon;

    Pegawai(int id, string nama, string alamat, string telepon)
        : id(id), nama(nama), alamat(alamat), telepon(telepon) {}
};

// Definisi kelas untuk Transaksi
class Transaksi {
public:
    int id;
    string tanggal;
    string jam;
    vector<int> produkIds;  // Menyimpan beberapa ID produk yang terlibat dalam transaksi
    vector<int> jumlahs;    // Menyimpan jumlah produk yang dibeli
    double totalHarga;
    int id_pegawai; // Menambahkan ID Pegawai yang melayani transaksi

    Transaksi(int id, string tanggal, string jam, vector<int> produkIds, vector<int> jumlahs, double totalHarga, int id_pegawai)
        : id(id), tanggal(tanggal), jam(jam), produkIds(produkIds), jumlahs(jumlahs), totalHarga(totalHarga), id_pegawai(id_pegawai) {}
};

// Kelas Aplikasi Inventori
class Inventori {
private:
    vector<Kategori> kategoriList;
    vector<Produk> produkList;
    vector<Supplier> supplierList;
    vector<SupplierProduk> supplierProdukList;
    vector<Pegawai> pegawaiList;
    vector<Transaksi> transaksiList;

public:
    // Menambah Kategori
    void tambahKategori() {
        int id;
        string namaKategori;

        cout << "Masukkan ID Kategori: ";
        cin >> id;
        cout << "Masukkan Nama Kategori: ";
        cin.ignore();  // Untuk membersihkan buffer
        getline(cin, namaKategori);

        Kategori newKategori(id, namaKategori);
        kategoriList.push_back(newKategori);
        cout << "Kategori berhasil ditambahkan!" << endl;
    }

    // Menambah Produk
    void tambahProduk() {
        int id, stok, kategori_id;
        double hargaJual;
        string nama, satuan;

        cout << "Masukkan ID Produk: ";
        cin >> id;
        cout << "Masukkan Nama Produk: ";
        cin.ignore();  // Untuk membersihkan buffer
        getline(cin, nama);
        cout << "Masukkan Harga Jual: ";
        cin >> hargaJual;
        cout << "Masukkan Stok Produk: ";
        cin >> stok;
        cout << "Masukkan ID Kategori Produk: ";
        cin >> kategori_id;
        cout << "Masukkan Satuan Produk (misalnya kg, buah): ";
        cin.ignore();
        getline(cin, satuan);

        Produk newProduk(id, nama, hargaJual, stok, kategori_id, satuan);
        produkList.push_back(newProduk);
        cout << "Produk berhasil ditambahkan!" << endl;
    }

    // Menampilkan Daftar Produk
    void lihatProduk() {
        if (produkList.empty()) {
            cout << "Tidak ada produk dalam inventori." << endl;
            return;
        }
        cout << "Daftar Produk:" << endl;
        for (auto& p : produkList) {
            string kategoriNama = getKategoriNamaById(p.kategori_id);
            cout << "ID: " << p.id << ", Nama: " << p.nama << ", Harga: " << p.hargaJual << ", Stok: " << p.stok << ", Kategori: " << kategoriNama << ", Satuan: " << p.satuan << endl;
        }
    }

    // Mengambil Nama Kategori Berdasarkan ID
    string getKategoriNamaById(int kategori_id) {
        for (auto& k : kategoriList) {
            if (k.id == kategori_id) {
                return k.namaKategori;
            }
        }
        return "Kategori Tidak Ditemukan";
    }

    // Menambah Supplier
    void tambahSupplier() {
        int id;
        string nama, telepon, alamat;

        cout << "Masukkan ID Supplier: ";
        cin >> id;
        cout << "Masukkan Nama Supplier: ";
        cin.ignore();  // Untuk membersihkan buffer
        getline(cin, nama);
        cout << "Masukkan Telepon Supplier: ";
        getline(cin, telepon);
        cout << "Masukkan Alamat Supplier: ";
        getline(cin, alamat);

        Supplier newSupplier(id, nama, telepon, alamat);
        supplierList.push_back(newSupplier);
        cout << "Supplier berhasil ditambahkan!" << endl;
    }

    // Menambah Relasi Supplier-Produk
    void tambahSupplierProduk() {
        int produkId, supplierId, jumlahMasuk;
        double hargaBeli;
        string tanggalMasuk, jamMasuk;

        cout << "Masukkan ID Produk yang disuplai: ";
        cin >> produkId;
        cout << "Masukkan ID Supplier: ";
        cin >> supplierId;
        cout << "Masukkan Jumlah Masuk: ";
        cin >> jumlahMasuk;
        cout << "Masukkan Harga Beli: ";
        cin >> hargaBeli;
        cout << "Masukkan Tanggal Masuk (YYYY-MM-DD): ";
        cin >> tanggalMasuk;
        cout << "Masukkan Jam Masuk (HH:MM): ";
        cin >> jamMasuk;

        SupplierProduk newSupplierProduk(produkId, supplierId, jumlahMasuk, hargaBeli, tanggalMasuk, jamMasuk);
        supplierProdukList.push_back(newSupplierProduk);

        // Update stok produk yang disuplai
        for (auto& p : produkList) {
            if (p.id == produkId) {
                p.stok += jumlahMasuk;  // Menambah stok produk
                break;
            }
        }

        cout << "Relasi Supplier-Produk berhasil ditambahkan!" << endl;
    }

    // Menambah Daftar Pegawai
    void tambahPegawai() {
        int id;
        string nama, alamat, telepon;

        cout << "Masukkan ID Pegawai: ";
        cin >> id;
        cout << "Masukkan Nama Pegawai: ";
        cin.ignore();  // Untuk membersihkan buffer
        getline(cin, nama);
        cout << "Masukkan Alamat Pegawai: ";
        getline(cin, alamat);
        cout << "Masukkan Telepon Pegawai: ";
        getline(cin, telepon);

        Pegawai newPegawai(id, nama, alamat, telepon);
        pegawaiList.push_back(newPegawai);
        cout << "Pegawai berhasil ditambahkan!" << endl;
    }

    // Mengurangi Stok Produk Setelah Transaksi
    void prosesTransaksi() {
        int id, id_pegawai;
        double totalHarga = 0.0;
        string tanggal, jam;
        string produkInput, jumlahInput;

        cout << "Masukkan ID Transaksi: ";
        cin >> id;
        cout << "Masukkan Tanggal (YYYY-MM-DD): ";
        cin >> tanggal;
        cout << "Masukkan Jam (HH:MM): ";
        cin >> jam;

        // Meminta input ID produk yang terlibat, dipisahkan dengan koma
        cout << "Masukkan ID Produk yang terlibat (pisahkan dengan koma): ";
        cin.ignore();  // Untuk membersihkan buffer
        getline(cin, produkInput);

        // Meminta input jumlah produk yang dibeli
        cout << "Masukkan Jumlah Produk yang dibeli (sesuai urutan ID produk, pisahkan dengan koma): ";
        getline(cin, jumlahInput);

        // Mengonversi input produk dan jumlah
        vector<int> produkIds = parseInput(produkInput);
        vector<int> jumlahs = parseInput(jumlahInput);

        // Memastikan jumlah produk dan jumlah yang dibeli sesuai
        if (produkIds.size() != jumlahs.size()) {
            cout << "Jumlah produk dan jumlah yang dibeli tidak cocok!" << endl;
            return;
        }

        // Hitung total harga
        totalHarga = calculateTotalHarga(produkIds, jumlahs);

        cout << "Masukkan ID Pegawai yang melayani transaksi: ";
        cin >> id_pegawai;

        // Menambahkan transaksi ke dalam daftar
        Transaksi newTransaksi(id, tanggal, jam, produkIds, jumlahs, totalHarga, id_pegawai);
        transaksiList.push_back(newTransaksi);

        // Update stok produk
        for (size_t i = 0; i < produkIds.size(); ++i) {
            for (auto& p : produkList) {
                if (p.id == produkIds[i]) {
                    p.stok -= jumlahs[i];
                }
            }
        }

        cout << "Transaksi berhasil!" << endl;
    }

    // Fungsi untuk mengonversi input string ke dalam vector<int> (menggunakan koma sebagai pemisah)
    vector<int> parseInput(const string& input) {
        vector<int> result;
        stringstream ss(input);
        string item;
        while (getline(ss, item, ',')) {
            result.push_back(stoi(item));  // Mengonversi string ke int dan menambahkannya ke vector
        }
        return result;
    }

    // Fungsi untuk menghitung total harga transaksi
    double calculateTotalHarga(const vector<int>& produkIds, const vector<int>& jumlahs) {
        double total = 0.0;
        // Hitung total harga berdasarkan harga produk dan jumlah produk yang dibeli
        for (size_t i = 0; i < produkIds.size(); ++i) {
            // Cari harga jual produk berdasarkan produkId
            for (auto& p : produkList) {
                if (p.id == produkIds[i]) {
                    total += p.hargaJual * jumlahs[i];  // Total harga produk = harga * jumlah
                    break;
                }
            }
        }
        return total;
    }

    // Menampilkan Riwayat Transaksi
    void lihatTransaksi() {
        if (transaksiList.empty()) {
            cout << "Tidak ada transaksi." << endl;
            return;
        }
        cout << "Riwayat Transaksi:" << endl;
        for (auto& t : transaksiList) {
            cout << "ID: " << t.id << ", Tanggal: " << t.tanggal << ", Jam: " << t.jam << ", Total Harga: " << t.totalHarga << ", Pegawai ID: " << t.id_pegawai << endl;
            cout << "Produk IDs: ";
            for (auto& p : t.produkIds) {
                cout << p << " ";
            }
            cout << endl;
        }
    }

    // Menampilkan Daftar Relasi Supplier dengan Produk
    void lihatRelasiSupplierProduk() {
        if (supplierProdukList.empty()) {
            cout << "Tidak ada relasi supplier-produk." << endl;
            return;
        }
        cout << "Relasi Supplier-Produk:" << endl;
        for (auto& sp : supplierProdukList) {
            cout << "Produk ID: " << sp.produkId << ", Supplier ID: " << sp.supplierId << ", Jumlah Masuk: " << sp.jumlahMasuk << ", Harga Beli: " << sp.hargaBeli << ", Tanggal Masuk: " << sp.tanggalMasuk << ", Jam Masuk: " << sp.jamMasuk << endl;
        }
    }

    // Menampilkan Daftar Pegawai
    void lihatPegawai() {
        if (pegawaiList.empty()) {
            cout << "Tidak ada pegawai dalam daftar." << endl;
            return;
        }
        cout << "Daftar Pegawai:" << endl;
        for (auto& p : pegawaiList) {
            cout << "ID: " << p.id << ", Nama: " << p.nama << ", Alamat: " << p.alamat << ", Telepon: " << p.telepon << endl;
        }
    }

    // Menyimpan Data Transaksi ke File
    void simpanTransaksiKeFile() {
        ofstream file("transaksi.txt");
        if (!file) {
            cout << "Error membuka file!" << endl;
            return;
        }
        for (auto& t : transaksiList) {
            file << "ID: " << t.id << ", Tanggal: " << t.tanggal << ", Jam: " << t.jam << ", Produk IDs: ";
            for (size_t i = 0; i < t.produkIds.size(); ++i) {
                file << t.produkIds[i] << " (Jumlah: " << t.jumlahs[i] << ")";
                if (i < t.produkIds.size() - 1) file << ", ";
            }
            file << ", Total Harga: " << t.totalHarga << ", Pegawai ID: " << t.id_pegawai << endl;
        }
        file.close();
        cout << "Data transaksi berhasil disimpan ke transaksi.txt" << endl;
    }

    // Menyimpan Data Produk ke File
    void simpanProdukKeFile() {
        ofstream file("produk.txt");
        if (!file) {
            cout << "Error membuka file!" << endl;
            return;
        }
        for (auto& p : produkList) {
            string kategoriNama = getKategoriNamaById(p.kategori_id);
            file << "ID: " << p.id << ", Nama: " << p.nama << ", Harga: " << p.hargaJual << ", Stok: " << p.stok << ", Kategori: " << kategoriNama << ", Satuan: " << p.satuan << endl;
        }
        file.close();
        cout << "Data produk berhasil disimpan ke produk.txt" << endl;
    }
};

int main() {
    Inventori inv;
    int pilihan;

    do {
        cout << "\nMenu Aplikasi Inventori" << endl;
        cout << "1. Tambah Kategori" << endl;
        cout << "2. Tambah Produk" << endl;
        cout << "3. Lihat Produk" << endl;
        cout << "4. Tambah Supplier" << endl;
        cout << "5. Tambah Relasi Supplier-Produk" << endl;
        cout << "6. Proses Transaksi" << endl;
        cout << "7. Lihat Riwayat Transaksi" << endl;
        cout << "8. Lihat Relasi Supplier-Produk" << endl;
        cout << "9. Tambah Pegawai" << endl;
        cout << "10. Lihat Pegawai" << endl;
        cout << "11. Simpan Transaksi ke File" << endl;
        cout << "12. Simpan Produk ke File" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: inv.tambahKategori(); break;
            case 2: inv.tambahProduk(); break;
            case 3: inv.lihatProduk(); break;
            case 4: inv.tambahSupplier(); break;
            case 5: inv.tambahSupplierProduk(); break;
            case 6: inv.prosesTransaksi(); break;
            case 7: inv.lihatTransaksi(); break;
            case 8: inv.lihatRelasiSupplierProduk(); break;
            case 9: inv.tambahPegawai(); break;
            case 10: inv.lihatPegawai(); break;
            case 11: inv.simpanTransaksiKeFile(); break;
            case 12: inv.simpanProdukKeFile(); break;
            case 0: cout << "Terima kasih! Program selesai." << endl; break;
            default: cout << "Pilihan tidak valid!" << endl; break;
        }
    } while (pilihan != 0);

    return 0;
}