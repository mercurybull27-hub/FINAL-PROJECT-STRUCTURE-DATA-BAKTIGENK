#include "kurir.h"

void createBST(adrBST &root) {
    root = nullptr;
}

adrBST createNodeBST(const InfoResi &x) {
    adrBST N = new NodeBST;
    N->info = x;
    N->left = nullptr;
    N->right = nullptr;
    return N;
}

void insertBST(adrBST &root, const InfoResi &x) {
    if (root == nullptr) {
        root = createNodeBST(x);
    } else if (x.resi < root->info.resi) {
        insertBST(root->left, x);
    } else if (x.resi > root->info.resi) {
        insertBST(root->right, x);
    }
}

adrBST searchBST(adrBST root, const string &key) {
    adrBST hasil;
    if (root == nullptr) {
        hasil = nullptr;
    } else if (key == root->info.resi) {
        hasil = root;
    } else if (key < root->info.resi) {
        hasil = searchBST(root->left, key);
    } else {
        hasil = searchBST(root->right, key);
    }
    return hasil;
}

adrBST nodeMin(adrBST root) {
    adrBST N = root;
    if (N != nullptr) {
        while (N->left != nullptr) {
            N = N->left;
        }
    }
    return N;
}

adrBST nodeMax(adrBST root) {
    adrBST N = root;
    if (N != nullptr) {
        while (N->right != nullptr) {
            N = N->right;
        }
    }
    return N;
}

void deleteBST(adrBST &root, const string &key) {
    adrBST temp;
    adrBST pengganti;
    if (root != nullptr) {
        if (key < root->info.resi) {
            deleteBST(root->left, key);
        } else if (key > root->info.resi) {
            deleteBST(root->right, key);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                 delete root;
                 root = nullptr;
            } else if (root->left == nullptr) {
                 temp = root;
                 root = root->right;
                 delete temp;
            } else if (root->right == nullptr) {
                 temp = root;
                 root = root->left;
                 delete temp;
            } else {
                 pengganti = nodeMin(root->right);
                 root->info = pengganti->info;
                 deleteBST(root->right, pengganti->info.resi);
            }
        }
    }
}

void inOrder(adrBST root) {
    if (root != nullptr) {
        inOrder(root->left);
        cout << root->info.resi << " ";
        inOrder(root->right);
    }
}

void preOrder(adrBST root) {
    if (root != nullptr) {
        cout << root->info.resi << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrBST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cout << root->info.resi << " ";
    }
}

int tinggiBST(adrBST root) {
    int t, a, b;
    if (root == nullptr) {
        t = 0;
    } else {
        a = tinggiBST(root->left);
        b = tinggiBST(root->right);
        if (a > b) {
             t = 1 + a;
        } else {
             t = 1 + b;
        }
    }
    return t;
}

int jumlahNodeBST(adrBST root) {
    int n;
    if (root == nullptr) {
        n = 0;
    } else {
        n = 1 + jumlahNodeBST(root->left) + jumlahNodeBST(root->right);
    }
    return n;
}

void tampilInfoBST(adrBST root) {
    if (root == nullptr) {
        cout << "BST kosong." << endl;
    } else {
        cout << "Minimum     : " << nodeMin(root)->info.resi << endl;
        cout << "Maksimum    : " << nodeMax(root)->info.resi << endl;
        cout << "Tinggi      : " << tinggiBST(root) << endl;
        cout << "Jumlah node : " << jumlahNodeBST(root) << endl;
    }
}

void lacakPaket(adrBST root, const ListKurir &L, const string &resi) {
    adrBST N = searchBST(root, resi);
    adrKurir K;
    if (N == nullptr) {
        cout << "Nomor resi tidak ditemukan." << endl;
    } else {
        cout << "Resi    : " << N->info.resi << endl;
        cout << "Status : " << N->info.status << endl;
        if (N->info.paket != nullptr) {
             cout << "Penerima : " << N->info.paket->info.penerima << endl;
             cout << "Alamat   : " << N->info.paket->info.alamat << endl;
             cout << "Berat    : " << N->info.paket->info.berat << " kg" << endl;
        }
        K = cariKurir(L, N->info.idKurir);
        if (K != nullptr) {
             cout << "Kurir    : " << K->info.nama << " [" << K->info.id << "]"
                  << " - Wilayah " << K->info.wilayah << endl;
        } else {
             cout << "Kurir    : " << N->info.idKurir << endl;
        }
    }
}

void submenuBST(adrBST root) {
    string item[4] = {
        "1. Traversal in-order",
        "2. Traversal pre-order",
        "3. Traversal post-order",
        "4. Min, max, tinggi, jumlah node"
    };
    int pilih = -1;
    tampilKotakMenu("PELACAKAN RESI (BST)", item, 4, "0. Kembali");
    while (pilih != 0) {
        cout << "Pilih (0 = kembali): ";
        cin >> pilih;
        if (pilih == 1) {
            inOrder(root);
            cout << endl;
        } else if (pilih == 2) {
            preOrder(root);
            cout << endl;
        } else if (pilih == 3) {
            postOrder(root);
            cout << endl;
        } else if (pilih == 4) {
            tampilInfoBST(root);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}

void submenuKhusus(ListKurir &L, adrBST &root) {
    string item[4] = {
        "1. Lacak paket + kurir pembawa",
        "2. Ubah status paket",
        "3. Pindahkan paket antar kurir",
        "4. Kurir berat terbesar"
    };
    string a, b;
    int pilih = -1;
    tampilKotakMenu("FITUR KHUSUS", item, 4, "0. Kembali");
    while (pilih != 0) {
        cout << "Pilih (0 = kembali): ";
        cin >> pilih;
        if (pilih == 1) {
            bacaTeks("Nomor resi : ", a);
            lacakPaket(root, L, a);
        } else if (pilih == 2) {
            bacaTeks("Nomor resi : ", a);
            bacaTeks("Status baru (diproses/dikirim/diterima) : ", b);
            ubahStatusPaket(L, root, a, b);
        } else if (pilih == 3) {
            bacaTeks("ID kurir asal   : ", a);
            bacaTeks("ID kurir tujuan : ", b);
            pindahkanPaket(L, root, a, b);
        } else if (pilih == 4) {
            kurirBeratTerbesar(L);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}
