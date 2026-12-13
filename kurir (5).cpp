#include "kurir.h"

void createListKurir(ListKurir &L) {
    L.first = nullptr;
}

adrKurir createNodeKurir(const string &id, const string &nama, const string &wilayah) {
    adrKurir P = new ElmKurir;
    P->info.id = id;
    P->info.nama = nama;
    P->info.wilayah = wilayah;
    P->info.jumlahTerkirim = 0;
    createListPaket(P->paket);
    P->next = nullptr;
    return P;
}

void insertLastKurir(ListKurir &L, adrKurir P) {
    adrKurir Q;
    if (L.first == nullptr) {
        L.first = P;
    } else {
        Q = L.first;
        while (Q->next != nullptr) {
             Q = Q->next;
        }
        Q->next = P;
    }
}

void tambahKurir(ListKurir &L, const string &id, const string &nama, const string &wilayah) {
    if (cariKurir(L, id) != nullptr) {
        cout << "ID kurir sudah terdaftar." << endl;
    } else {
        insertLastKurir(L, createNodeKurir(id, nama, wilayah));
        cout << "Kurir " << id << " berhasil ditambahkan." << endl;
    }
}

void hapusKurir(ListKurir &L, adrBST &root, const string &idKurir) {
    adrKurir P = L.first;
    adrKurir prev = nullptr;
    adrPaket C;
    while (P != nullptr && P->info.id != idKurir) {
        prev = P;
        P = P->next;
    }
    if (P == nullptr) {
        cout << "Kurir tidak ditemukan." << endl;
    } else {
        while (P->paket.first != nullptr) {
             C = P->paket.first;
             P->paket.first = C->next;
             deleteBST(root, C->info.resi);
             delete C;
        }
        if (prev == nullptr) {
             L.first = P->next;
        } else {
             prev->next = P->next;
        }
        delete P;
        cout << "Kurir beserta paketnya berhasil dihapus." << endl;
    }
}

adrKurir cariKurir(const ListKurir &L, const string &id) {
    adrKurir P = L.first;
    while (P != nullptr && P->info.id != id) {
        P = P->next;
    }
    return P;
}

int hitungPaketKurir(adrKurir K) {
    int n = 0;
    adrPaket P = K->paket.first;
    while (P != nullptr) {
        n++;
        P = P->next;
    }
    return n;
}

void tampilKurirBesertaPaket(const ListKurir &L, const ListPaket &pool) {
    adrKurir K = L.first;
    adrPaket P;
    if (K == nullptr) {
        cout << "Belum ada kurir." << endl;
    }
    while (K != nullptr) {
        cout << "[" << K->info.id << "] " << K->info.nama
             << " (Wilayah: " << K->info.wilayah << ")" << endl;
        P = K->paket.first;
        if (P == nullptr) {
            cout << "    (tidak membawa paket)" << endl;
        }
        while (P != nullptr) {
            tampilPaket(P);
            P = P->next;
        }
        K = K->next;
    }
    if (pool.first != nullptr) {
        cout << "[Paket tanpa kurir]" << endl;
        P = pool.first;
        while (P != nullptr) {
            tampilPaket(P);
            P = P->next;
         }
    }
}

void pindahkanPaket(ListKurir &L, adrBST &root, const string &idAsal, const string &idTujuan) {
    adrKurir A = cariKurir(L, idAsal);
    adrKurir B = cariKurir(L, idTujuan);
    adrPaket P;
    adrBST N;
    int n = 0;
    if (A == nullptr || B == nullptr) {
        cout << "Kurir asal/tujuan tidak ditemukan." << endl;
    } else if (A == B) {
        cout << "Kurir asal dan tujuan sama." << endl;
    } else if (A->info.wilayah != B->info.wilayah) {
        cout << "Wilayah kedua kurir berbeda, pemindahan dibatalkan." << endl;
    } else {
        while (A->paket.first != nullptr) {
             P = A->paket.first;
             A->paket.first = P->next;
             insertFirstPaket(B->paket, P);
             N = searchBST(root, P->info.resi);
             if (N != nullptr) {
                  N->info.idKurir = idTujuan;
             }
             n++;
        }
        cout << n << " paket dipindahkan dari " << idAsal << " ke " << idTujuan << "." << endl;
    }
}

float hitungTotalBerat(adrKurir K) {
    float total = 0;
    adrPaket P = K->paket.first;
    while (P != nullptr) {
        total = total + P->info.berat;
        P = P->next;
    }
    return total;
}

void kurirBeratTerbesar(const ListKurir &L) {
    adrKurir P = L.first;
    adrKurir maxK = nullptr;
    float maxB = -1;
    float b;
    while (P != nullptr) {
        b = hitungTotalBerat(P);
        if (b > maxB) {
             maxB = b;
             maxK = P;
        }
        P = P->next;
    }
    if (maxK == nullptr) {
        cout << "Belum ada kurir." << endl;
    } else {
        cout << "Kurir dengan total berat terbesar: " << maxK->info.nama
              << " [" << maxK->info.id << "] = " << maxB << " kg ("
              << hitungPaketKurir(maxK) << " paket)" << endl;
    }
}

void rekapKinerjaKurir(const ListKurir &L) {
    adrKurir K = L.first;
    if (K == nullptr) {
        cout << "Belum ada kurir." << endl;
    }
    while (K != nullptr) {
        cout << K->info.id << " | " << K->info.nama
             << " | Terkirim: " << K->info.jumlahTerkirim
             << " | Sedang dibawa: " << hitungPaketKurir(K) << endl;
        K = K->next;
    }
}

string rataKiri(const string &s, int lebar) {
    string hasil = s;
    while ((int)hasil.length() < lebar) {
        hasil = hasil + " ";
    }
    return hasil;
}

string rataTengah(const string &s, int lebar) {
    int sisa = lebar - (int)s.length();
    int kiri = sisa / 2;
    return string(kiri, ' ') + s + string(sisa - kiri, ' ');
}

void garis(char isi) {
    cout << "+" << string(LEBAR, isi) << "+" << endl;
}

void barisMenu(const string &teks) {
    cout << "|" << rataKiri("  " + teks, LEBAR) << "|" << endl;
}

void tampilKotakMenu(const string &judul, const string item[], int n, const string &akhir) {
    int i;
    cout << endl;
    garis('=');
    cout << "|" << rataTengah(judul, LEBAR) << "|" << endl;
    garis('-');
    for (i = 0; i < n; i++) {
        barisMenu(item[i]);
    }
    barisMenu(akhir);
    garis('=');
}

void tampilMenuUtama() {
    string item[6] = {
        "1. Data Kurir",
        "2. Data Paket",
        "3. Relasi Kurir - Paket",
        "4. Pelacakan Resi (BST)",
        "5. Fitur Khusus",
        "6. Fitur Saran"
    };
    tampilKotakMenu("DISTRIBUSI PAKET KURIR", item, 6, "0. Keluar");
}

void bacaTeks(const string &label, string &s) {
    cout << label;
    getline(cin >> ws, s);
}

void menuTambahKurir(ListKurir &L) {
    string id, nama, wilayah;
    bacaTeks("ID kurir : ", id);
    bacaTeks("Nama     : ", nama);
    bacaTeks("Wilayah  : ", wilayah);
    tambahKurir(L, id, nama, wilayah);
}

void submenuKurir(ListKurir &L, ListPaket &pool, adrBST &root) {
    string item[3] = {"1. Tambah kurir", "2. Hapus kurir (beserta paket)", "3. Cari kurir"};
    string a;
    int pilih = -1;
    tampilKotakMenu("DATA KURIR", item, 3, "0. Kembali");
    while (pilih != 0) {
        cout << "Pilih (0 = kembali): ";
        cin >> pilih;
        if (pilih == 1) {
            menuTambahKurir(L);
        } else if (pilih == 2) {
            bacaTeks("ID kurir : ", a);
            hapusKurir(L, root, a);
        } else if (pilih == 3) {
            menuCari(L, pool, true);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}
