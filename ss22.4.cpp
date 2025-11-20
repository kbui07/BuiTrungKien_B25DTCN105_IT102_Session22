#include <stdio.h>
#include <string.h>

struct Date {
    int ngay, thang, nam;
};

struct DonHang {
    char maDH[20];
    char tenKH[50];
    struct Date ngayDat;
    float tongTien;
    char trangThai[20];
};

void nhapDonHang(struct DonHang *dh) {
    printf("Nhap ma don hang: ");
    fgets(dh->maDH, sizeof(dh->maDH), stdin);

    printf("Nhap ten khach hang: ");
    fgets(dh->tenKH, sizeof(dh->tenKH), stdin);

    printf("Nhap ngay dat (ngay thang nam): ");
    scanf("%d %d %d", &dh->ngayDat.ngay, &dh->ngayDat.thang, &dh->ngayDat.nam);
    getchar();

    printf("Nhap tong tien: ");
    scanf("%f", &dh->tongTien);
    getchar();

    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    fgets(dh->trangThai, sizeof(dh->trangThai), stdin);
}

void hienThi(struct DonHang dh) {
    printf("\nMa DH: %s", dh.maDH);
    printf("Ten KH: %s", dh.tenKH);
    printf("Ngay dat: %02d/%02d/%04d\n", dh.ngayDat.ngay, dh.ngayDat.thang, dh.ngayDat.nam);
    printf("Tong tien: %.2f\n", dh.tongTien);
    printf("Trang thai: %s", dh.trangThai);
}

int main() {
    struct DonHang ds[100];
    int n = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap don hang\n");
        printf("2. Hien thi danh sach don hang\n");
        printf("3. Cap nhat trang thai don hang\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("7. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {

        case 1:
            printf("Nhap don hang moi\n");
            nhapDonHang(&ds[n]);
            n++;
            break;

        case 2:
            for (int i = 0; i < n; i++) {
                printf("Don hang %d:\n", i + 1);
                hienThi(ds[i]);
            }
            break;

        case 3: {
            char maUpdate[20];
            printf("Nhap ma don hang can cap nhat: ");
            fgets(maUpdate, sizeof(maUpdate), stdin);
            int index = -1;
            for (int i = 0; i < n; i++) {
                if (strcmp(ds[i].maDH, maUpdate) == 0) {
                    index = i;
                    break;
                }
            }
            if (index == -1) printf("Khong tim thay don hang!\n");
            else {
                printf("Nhap trang thai moi: ");
                fgets(ds[index].trangThai, sizeof(ds[index].trangThai), stdin);
                printf("Cap nhat thanh cong!\n");
            }
            break;
        }

        case 4: {
            char maXoa[20];
            printf("Nhap ma don hang can xoa: ");
            fgets(maXoa, sizeof(maXoa), stdin);
            int index = -1;
            for (int i = 0; i < n; i++) {
                if (strcmp(ds[i].maDH, maXoa) == 0) {
                    index = i;
                    break;
                }
            }

            if (index == -1) printf("Khong tim thay don hang!\n");
            else {
                for (int i = index; i < n - 1; i++)
                    ds[i] = ds[i + 1];
                n--;
                printf("Da xoa thanh cong!\n");
            }
            break;
        }

        case 5: {
            int opt;
            printf("1. Sap xep tang dan\n");
            printf("2. Sap xep giam dan\n");
            printf("Chon: ");
            scanf("%d", &opt);
            getchar();
            for (int i = 0; i < n - 1; i++) {
                for (int j = i + 1; j < n; j++) {
                    if ((opt == 1 && ds[i].tongTien > ds[j].tongTien) ||
                        (opt == 2 && ds[i].tongTien < ds[j].tongTien)) {
                        struct DonHang temp = ds[i];
                        ds[i] = ds[j];
                        ds[j] = temp;
                    }
                }
            }
            printf("Da sap xep xong!\n");
            break;
        }

        case 6: {
            char maTim[20];
            printf("Nhap ma don hang can tim: ");
            fgets(maTim, sizeof(maTim), stdin);

            int found = 0;
            for (int i = 0; i < n; i++) {
                if (strcmp(ds[i].maDH, maTim) == 0) {
                    hienThi(ds[i]);
                    found = 1;
                    break;
                }
            }
            if (!found) printf("Khong tim thay don hang!\n");
            break;
        }

        case 7:
            printf("Thoat chuong trinh!\n");
            break;

        default:
            printf("Lua chon khong hop le!\n");
        }

    } while (choice != 7);

    return 0;
}

