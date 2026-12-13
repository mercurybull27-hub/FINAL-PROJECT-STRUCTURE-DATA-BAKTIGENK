#include "kurir.h"

void createListPaket(ListPaket &LP) {
    LP.first = nullptr;
}

adrPaket createNodePaket(const string &resi, const string &penerima,
                         const string &alamat, float berat) {
    adrPaket P = new ElmPaket;
    P->info.resi = resi;
    P->info.penerima = penerima;
    P->info.alamat = alamat;
    P->info.berat = berat;
    P->info.status = "diproses";
    P->next = nullptr;
    return P;
}

void insertFirstPaket(ListPaket &LP, adrPaket P) {
    P->next = LP.first;
    LP.first = P;
}

void hapusPaketDariList(ListPaket &LP, const string &resi, adrPaket &hasil) {
    adrPaket P = LP.first;
    adrPaket prev = nullptr;
    while (P != nullptr && P->info.resi != resi) {
        prev = P;
        P = P->next;
    }
    if (P != nullptr) {
        if (prev == nullptr) {
            LP.first = P->next;
        } else {
            prev->next = P->next;
        }
        P->next = nullptr;
    }
    hasil = P;
}

void tambahPaket(ListKurir &L, adrBST &root, const string &idKurir, const string &resi,
                 const string &penerima, const string &alamat, float berat) {
    adrKurir K = cariKurir(L, idKurir);
    adrPaket P;
    InfoResi x;
    if (K == nullptr) {
        cout << "Kurir tidak ditemukan." << endl;
    } else if (searchBST(root, resi) != nullptr) {
        cout << "Nomor resi sudah terdaftar." << endl;
    } else {
        P = createNodePaket(resi, penerima, alamat, berat);
        insertFirstPaket(K->paket, P);
        x.resi = resi;
        x.idKurir = idKurir;
        x.paket = P;
        x.status = P->info.status;
        insertBST(root, x);
        cout << "Paket " << resi << " ditambahkan ke kurir " << idKurir << "." << endl;
    }
}

void hapusPaket(ListKurir &L, ListPaket &pool, adrBST &root, const string &resi) {
    adrKurir K = L.first;
    adrPaket P = nullptr;
    while (K != nullptr && P == nullptr) {
        hapusPaketDariList(K->paket, resi, P);
        K = K->next;
    }
    if (P == nullptr) {
        hapusPaketDariList(pool, resi, P);
    }
    if (P == nullptr) {
        cout << "Paket tidak ditemukan." << endl;
    } else {
        deleteBST(root, resi);
        delete P;
        cout << "Paket berhasil dihapus." << endl;
    }
}

void tambahRelasi(ListKurir &L, ListPaket &pool, adrBST &root,
                   const string &idKurir, const string &resi) {
    adrKurir K = cariKurir(L, idKurir);
    adrPaket P;
    adrBST N;
    if (K == nullptr) {
        cout << "Kurir tidak ditemukan." << endl;
    } else {
        hapusPaketDariList(pool, resi, P);
        if (P == nullptr) {
             cout << "Paket tidak ada di daftar paket tanpa kurir." << endl;
        } else {
             insertFirstPaket(K->paket, P);
             N = searchBST(root, resi);
             if (N != nullptr) {
                 N->info.idKurir = idKurir;
             }
             cout << "Relasi kurir " << idKurir << " - paket " << resi << " dibuat." << endl;
        }
    }
}

void hapusRelasi(ListKurir &L, ListPaket &pool, adrBST &root,
                  const string &idKurir, const string &resi) {
    adrKurir K = cariKurir(L, idKurir);
    adrPaket P = nullptr;
    adrBST N;
    if (K == nullptr) {
        cout << "Kurir tidak ditemukan." << endl;
    } else {
        hapusPaketDariList(K->paket, resi, P);
        if (P == nullptr) {
             cout << "Kurir tersebut tidak membawa paket itu." << endl;
        } else {
             insertFirstPaket(pool, P);
             N = searchBST(root, resi);
             if (N != nullptr) {
                 N->info.idKurir = "-";
             }
             cout << "Relasi berhasil diputus." << endl;
        }
    }
}

adrPaket cariPaket(const ListPaket &LP, const string &resi) {
    adrPaket P = LP.first;
    while (P != nullptr && P->info.resi != resi) {
        P = P->next;
    }
    return P;
}

bool cekRelasi(const ListKurir &L, const string &idKurir, const string &resi) {
    adrKurir K = cariKurir(L, idKurir);
    bool hasil = false;
    if (K != nullptr) {
        hasil = (cariPaket(K->paket, resi) != nullptr);
    }
    return hasil;
}

void tampilPaket(adrPaket P) {
    cout << "   - Resi: " << P->info.resi
         << " | Penerima: " << P->info.penerima
         << " | Alamat: " << P->info.alamat
         << " | Berat: " << P->info.berat << " kg"
         << " | Status: " << P->info.status << endl;
}

void tampilPaketBesertaKurir(const ListKurir &L, const ListPaket &pool) {
    adrKurir K = L.first;
    adrPaket P;
    while (K != nullptr) {
        P = K->paket.first;
        while (P != nullptr) {
            tampilPaket(P);
            cout << "      dibawa oleh: " << K->info.nama << " [" << K->info.id << "]" << endl;
            P = P->next;
        }
        K = K->next;
    }
    P = pool.first;
    while (P != nullptr) {
        tampilPaket(P);
        cout << "     dibawa oleh: (belum ada kurir)" << endl;
        P = P->next;
    }
}

int hitungKurirDariPaket(const ListKurir &L, const string &resi) {
    int n = 0;
    adrKurir K = L.first;
    while (K != nullptr) {
        if (cariPaket(K->paket, resi) != nullptr) {
            n++;
        }
        K = K->next;
    }
    return n;
}

void ubahStatusPaket(ListKurir &L, adrBST &root, const string &resi, const string &statusBaru) {
    adrBST N = searchBST(root, resi);
    adrKurir K;
    adrPaket P;
    if (N == nullptr) {
        cout << "Nomor resi tidak ditemukan." << endl;
    } else if (N->info.paket == nullptr) {
        cout << "Paket sudah diterima, status tidak dapat diubah." << endl;
    } else if (statusBaru != "diproses" && statusBaru != "dikirim" && statusBaru != "diterima") {
        cout << "Status tidak valid." << endl;
    } else {
        K = cariKurir(L, N->info.idKurir);
        if (K == nullptr) {
             cout << "Paket belum memiliki kurir." << endl;
        } else {
             N->info.status = statusBaru;
             N->info.paket->info.status = statusBaru;
             if (statusBaru == "diterima") {
                 hapusPaketDariList(K->paket, resi, P);
                 K->info.jumlahTerkirim++;
                 N->info.paket = nullptr;
                 delete P;
                 cout << "Paket diterima dan dihapus dari daftar kurir." << endl;
             } else {
                 cout << "Status diubah menjadi " << statusBaru << "." << endl;
             }
        }
    }
}

int estimasiOngkir(float berat) {
    int kg = (int)berat;
    if (berat > (float)kg) {
        kg++;
    }
    return kg * 10000;
}

void menuTambahPaket(ListKurir &L, adrBST &root) {
    string idK, resi, penerima, alamat;
    float berat;
    bacaTeks("ID kurir    : ", idK);
    bacaTeks("Nomor resi  : ", resi);
    bacaTeks("Penerima    : ", penerima);
    bacaTeks("Alamat      : ", alamat);
    cout << "Berat (kg)  : ";
    cin >> berat;
    tambahPaket(L, root, idK, resi, penerima, alamat, berat);
}

void menuCari(const ListKurir &L, const ListPaket &pool, bool cariKurirMode) {
    string kunci;
    adrKurir K;
    adrPaket P;
    adrKurir Q;
    if (cariKurirMode) {
        bacaTeks("ID kurir : ", kunci);
        K = cariKurir(L, kunci);
        if (K == nullptr) {
            cout << "Kurir tidak ditemukan." << endl;
        } else {
            cout << K->info.id << " | " << K->info.nama << " | " << K->info.wilayah << endl;
        }
    } else {
        bacaTeks("Nomor resi : ", kunci);
        P = nullptr;
        Q = L.first;
        while (Q != nullptr && P == nullptr) {
            P = cariPaket(Q->paket, kunci);
            Q = Q->next;
        }
        if (P == nullptr) {
            P = cariPaket(pool, kunci);
        }
        if (P == nullptr) {
            cout << "Paket tidak ditemukan." << endl;
        } else {
            tampilPaket(P);
        }
    }
}

void menuCekRelasi(const ListKurir &L) {
    string idK, resi;
    bacaTeks("ID kurir    : ", idK);
    bacaTeks("Nomor resi  : ", resi);
    if (cekRelasi(L, idK, resi)) {
        cout << "Kurir " << idK << " membawa paket " << resi << "." << endl;
    } else {
        cout << "Tidak berelasi." << endl;
    }
}

void menuHitung(const ListKurir &L) {
    string kunci;
    int pilih;
    adrKurir K;
    cout << "1. Paket milik kurir  2. Kurir dari paket : ";
    cin >> pilih;
    if (pilih == 1) {
        bacaTeks("ID kurir : ", kunci);
        K = cariKurir(L, kunci);
        if (K == nullptr) {
            cout << "Kurir tidak ditemukan." << endl;
        } else {
            cout << "Jumlah paket: " << hitungPaketKurir(K) << endl;
        }
    } else if (pilih == 2) {
        bacaTeks("Nomor resi : ", kunci);
        cout << "Jumlah kurir: " << hitungKurirDariPaket(L, kunci) << endl;
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuOngkir() {
    float berat;
    cout << "Berat paket (kg) : ";
    cin >> berat;
    cout << "Estimasi ongkir  : Rp" << estimasiOngkir(berat) << endl;
}

void submenuPaket(ListKurir &L, ListPaket &pool, adrBST &root) {
    string item[3] = {"1. Tambah paket ke kurir", "2. Hapus paket", "3. Cari paket"};
    string a;
    int pilih = -1;
    tampilKotakMenu("DATA PAKET", item, 3, "0. Kembali");
    while (pilih != 0) {
        cout << "Pilih (0 = kembali): ";
        cin >> pilih;
        if (pilih == 1) {
            menuTambahPaket(L, root);
        } else if (pilih == 2) {
            bacaTeks("Nomor resi : ", a);
            hapusPaket(L, pool, root, a);
        } else if (pilih == 3) {
            menuCari(L, pool, false);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}

void submenuRelasi(ListKurir &L, ListPaket &pool, adrBST &root) {
    string item[6] = {
        "1. Buat relasi (paket tanpa kurir)",
        "2. Hapus relasi kurir-paket",
        "3. Cek relasi kurir-paket",
        "4. Tampil kurir beserta paket",
        "5. Tampil paket beserta kurir",
        "6. Hitung paket / kurir"
    };
    string a, b;
    int pilih = -1;
    tampilKotakMenu("RELASI KURIR - PAKET", item, 6, "0. Kembali");
    while (pilih != 0) {
        cout << "Pilih (0 = kembali): ";
        cin >> pilih;
        if (pilih == 1) {
            bacaTeks("ID kurir    : ", a);
            bacaTeks("Nomor resi  : ", b);
            tambahRelasi(L, pool, root, a, b);
        } else if (pilih == 2) {
            bacaTeks("ID kurir    : ", a);
            bacaTeks("Nomor resi  : ", b);
            hapusRelasi(L, pool, root, a, b);
        } else if (pilih == 3) {
            menuCekRelasi(L);
        } else if (pilih == 4) {
            tampilKurirBesertaPaket(L, pool);
        } else if (pilih == 5) {
            tampilPaketBesertaKurir(L, pool);
        } else if (pilih == 6) {
            menuHitung(L);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}

void submenuSaran(const ListKurir &L) {
    string item[2] = {"1. Estimasi ongkos kirim", "2. Rekap kinerja kurir"};
    int pilih = -1;
    tampilKotakMenu("FITUR SARAN", item, 2, "0. Kembali");
    while (pilih != 0) {
        cout << "Pilih (0 = kembali): ";
        cin >> pilih;
        if (pilih == 1) {
            menuOngkir();
        } else if (pilih == 2) {
            rekapKinerjaKurir(L);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}
