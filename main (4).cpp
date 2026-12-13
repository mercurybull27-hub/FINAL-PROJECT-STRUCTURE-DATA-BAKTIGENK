#include "kurir.h"

int main() {
    ListKurir L;
    ListPaket pool;
    adrBST root;
    int pilih = -1;
    createListKurir(L);
    createListPaket(pool);
    createBST(root);
    while (pilih != 0) {
        tampilMenuUtama();
        cout << "Pilih: ";
        cin >> pilih;
        if (pilih == 1) {
            submenuKurir(L, pool, root);
        } else if (pilih == 2) {
            submenuPaket(L, pool, root);
        } else if (pilih == 3) {
            submenuRelasi(L, pool, root);
        } else if (pilih == 4) {
            submenuBST(root);
        } else if (pilih == 5) {
            submenuKhusus(L, root);
        } else if (pilih == 6) {
            submenuSaran(L);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
    }
    cout << "Program selesai." << endl;
    return 0;
}
