#include "mylib.h"
#include <iostream>
#include <string>
#define sl_ground 90
using namespace std;
// Khai báo các biến tọa độ và các biến cần thiết khác
int h = 6, xdino = 25, xdat = 10, jump = 14, highestScore = 0;
bool kt_jump = false;
// Khai báo mảng mặt đất
char ground[3][137];
class Character
{
private:
    // Khai báo mảng nhân vật
    string character[6][7] = {
        {
            "              ",
            "          o-o ",
            "        /(\\_/)",
            ".__.---' /`-' ",
            " `.__. )/,,   ",
            "     //       ",
            "    ^^        ",
        },
        {
            "              ",
            "              ",
            "              ",
            "              ",
            "  (\\_/)      ",
            "  (._.)       ",
            " c(\")(\")    ",
        },
        {
            "              ",
            "              ",
            "              ",
            "  /\\_/\\       ",
            " (=o.o=)      ",
            " (> ^ <)      ",
            "   ^ ^        ",
        },
        {
            "              ",
            "              ",
            "       ^__^   ",
            "  ____//(oo)  ",
            "/(/    //(..) ",
            " ||---||      ",
            " ^^   ^^      ",
        },
        {
            "              ",
            "              ",
            "              ",
            " (\\___/)       ",
            " (='.'=)      ",
            " (\")_(\")      ",
            "  ()-()       ",
        },
        {
            "              ",
            "              ",
            "              ",
            "   v^v        ",
            "  (--z)>      ",
            "!x(<<__)      ",
            "              ",
        },
    };

public:
    void Draw_Character(int x, int y, int z)
    {
        for (int i = 0; i < 7; i++)
        {
            gotoXY(x, y);
            cout << character[z][i];
            y++;
        }
    }
    // Hàm vẽ nhân vật khủng long trong chức năng chọn nhân vật
    void Draw_Dinosaur(int width, int height)
    {
        for (int i = 9; i < 15; i++)
        {
            gotoXY((width / 4) - 14 / 2, i + ((height - 30) / 2));
            cout << character[0][i - 8];
        }
    }
    // Hàm vẽ nhân vật thỏ trong chức năng chọn nhân vật
    void Draw_Rabbit(int width, int height)
    {
        for (int i = 9; i < 14; i++)
        {
            gotoXY((width - 7) / 2, i + ((height - 30) / 2));
            cout << character[1][i - 7];
        }
    }
    // Hàm vẽ nhân vật mèo trong chức năng chọn nhân vật
    void Draw_Cat(int width, int height)
    {
        for (int i = 9; i < 15; i++)
        {
            gotoXY((width * 3 / 4) - 8 / 2, i + ((height - 30) / 2));
            cout << character[2][i - 8];
        }
    }
    // Hàm vẽ nhân vật ngựa trong chức năng chọn nhân vật
    void Draw_Horse(int width, int height)
    {
        for (int i = 20; i < 25; i++)
        {
            gotoXY((width / 4) - 13 / 2, i + ((height - 30) / 2));
            cout << character[3][i - 18];
        }
    }
    // Hàm vẽ nhân vật gấu trong chức năng chọn nhân vật
    void Draw_Bear(int width, int height)
    {
        for (int i = 19; i < 24; i++)
        {
            gotoXY((width - 7) / 2, i + ((height - 30) / 2));
            cout << character[4][i - 17];
        }
    }
    // Hàm vẽ nhân vật chim trong chức năng chọn nhân vật
    void Draw_Bird(int width, int height)
    {
        for (int i = 19; i < 25; i++)
        {
            gotoXY((width * 3 / 4) - 8 / 2, i + ((height - 30) / 2));
            cout << character[5][i - 18];
        }
    }
};
class Ground
{
public:
    void Create_Terrain(int i)
    {
        int v = rand() % (15 - 1 + 1) + 1;
        switch (v)
        {
        case 1:
        {
            ground[1][i] = '.';
            ground[2][i] = ' ';
            break;
        }
        case 2:
        {
            ground[1][i] = '-';
            ground[2][i] = ' ';
            break;
        }
        case 3:
        {
            ground[1][i] = '`';
            ground[2][i] = ' ';
            break;
        }
        case 4:
        {
            ground[1][i] = 248;
            ground[2][i] = ' ';
            break;
        }
        case 5:
        {
            ground[1][i] = ' ';
            ground[2][i] = '.';
            break;
        }
        case 6:
        {
            ground[1][i] = ' ';
            ground[2][i] = '-';
            break;
        }
        case 7:
        {
            ground[1][i] = ' ';
            ground[2][i] = '`';
            break;
        }
        case 8:
        {
            ground[1][i] = ' ';
            ground[2][i] = 'o';
            break;
        }
        default:
        {
            ground[1][i] = ' ';
            ground[2][i] = ' ';
            break;
        }
        }
    }
    // Hàm khởi tạo nền đất cho trò chơi
    void Initialize_Terrain(int width, int height)
    {
        for (int i = 0; i < width - 20; i++)
        {
            ground[0][i] = '_';
            Create_Terrain(i);
        }
        ground[0][abs(width - 20)] = '\0';
        ground[1][abs(width - 20)] = '\0';
        ground[2][abs(width - 20)] = '\0';
    }
    // Hàm vẽ mặt đất cho trò chơi
    // Hàm còn giúp tránh cho việc xung đột khi vẽ chân nhân vật và mặt đất trùng nhau
    // Hàm được gọi trong hàm di_chuyen_tree(), play(), menu(), và main()
    // Hàm được truyền giá trị z vào để vẽ nền cho từng nhân vật
    void Draw_Terrain(int z, int width, int height, int ydat)
    {
        // Vẽ nền đất cho nhân vật khủng long
        if (z == 0)
        {
            if (kt_jump == false) // Vẽ chân nhân vật khủng long khi đang chạy trên mặt đất
            {
                ground[0][xdino + 4 - xdat] = '^';
                ground[0][xdino + 5 - xdat] = '^';
            }
            else
            {
                ground[0][xdino + 4 - xdat] = '_';
                ground[0][xdino + 5 - xdat] = '_';
            }
        }
        // Vẽ nền đất cho nhân vật thỏ
        else if (z == 1)
        {
            if (kt_jump == false) // Vẽ chân nhân vật thỏ khi đang chạy trên mặt đất
            {
                ground[0][xdino + 1 - xdat] = 'c';
                ground[0][xdino + 2 - xdat] = '(';
                ground[0][xdino + 3 - xdat] = '"';
                ground[0][xdino + 4 - xdat] = ')';
                ground[0][xdino + 5 - xdat] = '(';
                ground[0][xdino + 6 - xdat] = '"';
                ground[0][xdino + 7 - xdat] = ')';
            }
            else
            {
                ground[0][xdino + 1 - xdat] = '_';
                ground[0][xdino + 2 - xdat] = '_';
                ground[0][xdino + 3 - xdat] = '_';
                ground[0][xdino + 4 - xdat] = '_';
                ground[0][xdino + 5 - xdat] = '_';
                ground[0][xdino + 6 - xdat] = '_';
                ground[0][xdino + 7 - xdat] = '_';
            }
        }
        // Vẽ nền đất cho nhân vật mèo
        else if (z == 2)
        {
            if (kt_jump == false) // Vẽ chân nhân vật mèo khi đang chạy trên mặt đất
            {
                ground[0][xdino + 3 - xdat] = '^';
                ground[0][xdino + 5 - xdat] = '^';
            }
            else
            {
                ground[0][xdino + 3 - xdat] = '_';
                ground[0][xdino + 5 - xdat] = '_';
            }
        }
        // Vẽ nền đất cho nhân vật ngựa
        else if (z == 3)
        {
            if (kt_jump == false) // Vẽ chân nhân vật ngựa khi đang chạy trên mặt đất
            {
                ground[0][xdino + 1 - xdat] = '^';
                ground[0][xdino + 2 - xdat] = '^';
                ground[0][xdino + 6 - xdat] = '^';
                ground[0][xdino + 7 - xdat] = '^';
            }
            else
            {
                ground[0][xdino + 1 - xdat] = '_';
                ground[0][xdino + 2 - xdat] = '_';
                ground[0][xdino + 6 - xdat] = '_';
                ground[0][xdino + 7 - xdat] = '_';
            }
        }
        // Vẽ nền đất cho nhân vật gấu
        else if (z == 4)
        {
            if (kt_jump == false) // Vẽ chân nhân vật gấu khi đang chạy trên mặt đất
            {
                ground[0][xdino + 2 - xdat] = '(';
                ground[0][xdino + 3 - xdat] = ')';
                ground[0][xdino + 4 - xdat] = '-';
                ground[0][xdino + 5 - xdat] = '(';
                ground[0][xdino + 6 - xdat] = ')';
            }
            else
            {
                ground[0][xdino + 2 - xdat] = '_';
                ground[0][xdino + 3 - xdat] = '_';
                ground[0][xdino + 4 - xdat] = '_';
                ground[0][xdino + 5 - xdat] = '_';
                ground[0][xdino + 6 - xdat] = '_';
            }
        }
        // Vẽ nền đất cho nhân vật chim
        else
        {
            if (kt_jump == false) // Vẽ chân nhân vật chim khi đang chạy trên mặt đất
            {
                ground[0][xdino + 4 - xdat] = '_';
                ground[0][xdino + 5 - xdat] = '_';
            }
            else
            {
                ground[0][xdino + 4 - xdat] = '_';
                ground[0][xdino + 5 - xdat] = '_';
            }
        }
        // Vẽ nền đất
        for (int i = 0; i < 3; i++)
        {
            gotoXY(xdat, ydat + i);
            cout << ground[i];
        }
    }
    // Hàm tạo cho mặt đất chuyển động bằng cách thay đổi phần tử trong mảng thông qua hàm tao_dat()
    void Move_Terrain(int z, int width, int height, int ydat)
    {
        for (int i = 0; i < width - 20 - 1; i++)
        {
            // Gán dữ liệu mặt đất từ mảng trước vào mảng sau
            ground[1][i] = ground[1][i + 1];
            ground[2][i] = ground[2][i + 1];
        }
        Create_Terrain(width - 20 - 1);
        Draw_Terrain(z, width, height, ydat);
    }
};
class Tree
{
private:
    // Khai báo mảng vật cản
    string tree[7][5]{
        {
            "   ++   ",
            "+  ++  +",
            "+  +++++",
            "+++++   ",
            "   ++   ",
        },
        {
            "   ++   ",
            "+  ++  +",
            "+  ++  +",
            "++++++++",
            "   ++   ",
        },
        {
            "   ++   ",
            "+  ++  +",
            "+++++  +",
            "   +++++",
            "   ++   ",
        },
        {
            "   ++  +",
            "   +++++",
            "+  ++   ",
            "+++++   ",
            "   ++   ",
        },
        {
            "        ",
            "   ++   ",
            " + ++ + ",
            " ++++++ ",
            "   ++   ",
        },
        {
            "   ++   ",
            "+  +++++",
            "+  ++   ",
            "+++++  +",
            "   +++++",
        },
        {
            "  ____  ",
            "<(o---) ",
            "(__>>_)o",
            "  ^ ^   ",
            "        ",
        },

    };

public:
    // Hàm vẽ chướng ngại vật
    // Được gọi trong hàm di_chuyen_tree(), menu() và main()
    // Hàm được truyền giá trị x để lấy tọa độ vẽ cây và ht để vẽ hình chướng ngại vật cụ thể
    void Draw_Tree(int x, int ht, int wight, int height, int ydat)
    {
        int y = ydat - 5; // Chướng ngại vật có chiều cao bằng 5
        for (int i = 0; i < 5; i++)
        {
            gotoXY(x, y + i);
            cout << tree[ht][i];
        }
    }
    // Hàm dùng để xóa dữ liệu thừa khi chướng ngại vật di chuyển
    // Được gọi lại ở hàm di_chuyen_tree() để xử lý việc xóa
    void Clear_Tree(int x, int width, int height, int ydat)
    {
        int y = ydat - 5;
        for (int i = 0; i < 5; i++)
        {
            gotoXY(x + 8, y + i);
            cout << " ";
        }
    }
    // Hàm dùng để chuyển đổi dữ liệu trong mảng lưu trữ cây
    // Hàm được gọi trong hàm di_chuyen_tree()
    // Hàm này giúp hạn chế việc duyệt qua toàn bộ mảng t[] để vẽ hoặc xoá cây khi chúng di chuyển trên màn hình
    // thay vào đó, chỉ cần duyệt qua số lượng cây hiện có được lưu trong nt
    // a[] : t[] trong hàm play()
    // b[] : ht[] trong hàm play()
    // n : nt của hàm play() qua hàm di_chuyen_tree()
    void Clear(int a[], int b[], int &n, int vt)
    {
        for (int i = vt; i < n - 1; i++)
        {
            a[i] = a[i + 1]; // Gán tọa độ chướng ngại vật sau cho chướng ngại vật trước
            b[i] = b[i + 1]; // Gán hình dạng chướng ngại vật sau cho chướng ngại vật trước
        }
        n--; // Đồng nghĩa với việc nt giảm
    }
    // Hàm dùng để tọa hiệu ứng di chuyển chướng ngại vật
    // t[], nt, ht[] : được định nghĩa tại hàm play()
    void Move_Tree(int t[], int &nt, int ht[], int width, int height, int ydat)
    {
        // Khi chướng ngại vật đầu tiên chạm vào khung bên trái ta tiến hành xóa và gán chuyển đổi dữ liệu
        if (t[0] == xdat)
        {
            Clear(t, ht, nt, 0);
            for (int i = 0; i < 9; i++)
            {
                Clear_Tree(xdat - i, width, height, ydat);
            }
        }
        // Di chuyển chướng ngại vật dần dần về bên trái
        for (int i = 0; i < nt; i++)
        {
            Draw_Tree(t[i], ht[i], width, height, ydat);
            Clear_Tree(t[i], width, height, ydat);
            t[i]--;
        }
    }
};
class Wall
{
public:
    // Hàm vẽ khung trò chơi
    void Draw_Wall(int width, int height)
    {
        for (int y = 2; y <= height - 3; y++)
        {
            gotoXY(xdat - 2, y);
            cout << ".";
            gotoXY(xdat + width - 20 + 1, y);
            cout << ".";
        }
        for (int x = xdat; x <= xdat + width - 20 + 1; x++)
        {
            gotoXY(x - 1, 2);
            cout << ".";
            gotoXY(x - 1, height - 3);
            cout << ".";
        }
    }
};
class Notification
{
public:
    // Hàm in hiển thị thông báo mức độ cho người chơi
    // Được gọi trong hàm main() và play()
    void Level_Notification(int e, int width, int height, int language)
    {
        if (language == 0)
        {
            if (e == 30)
            {
                gotoXY((width - 10) / 2, 3);
                cout << "Mức độ: Dễ";
            }
            else if (e == 17)
            {
                gotoXY((width - 18) / 2, 3);
                cout << "Mức độ: Trung bình";
            }
            else if (e == 2)
            {
                gotoXY((width - 11) / 2, 3);
                cout << "Mức độ: Khó";
            }
        }
        else if (language == 1)
        {
            if (e == 30)
            {
                gotoXY((width - 16) / 2, 3);
                cout << "Difficulty: Easy";
            }
            else if (e == 17)
            {
                gotoXY((width - 18) / 2, 3);
                cout << "Difficulty: Normal";
            }
            else if (e == 2)
            {
                gotoXY((width - 16) / 2, 3);
                cout << "Difficulty: Hard";
            }
        }
    }
};
class Game
{
private:
    Wall wall;
    Character character;
    Ground ground;
    Tree tree;
    Notification notification;
    string Space = "              "; // Khoảng trắng để chèn xóa dữ liệu cũ
    // Khai báo mảng nhân vật khi die
    string Die[6][2] = {
        {
            "          x-x ",
            "       +/(\\_/)",
        },
        {
            "  (\\_/)",
            "  (x_x) ",
        },
        {
            "  /\\_/\\",
            " (=x.x=)",
        },
        {
            "       ^__^",
            "  ____//(xx)",
        },
        {
            " (\\___/)",
            " (=x.x=)",
        },
        {
            "   v^v",
            "  (--z)>",
        },
    };

public:
    void Play(int e, int z, int width, int height, int ydino, int ydat, int language)
    {
        int score = 0;                                    // Biến đếm tính điểm
        int screen = 0;                                   // Biến đếm để đổi sáng tối (Ngày và đêm)
        int set_background_black;                         // Biến tạo ngẫu nhiên giá trị để đổi sáng tôi (Ngày và đêm)
        int random_tree = rand() % (800 - 600 + 1) + 600; // Biến tạo ngẫu nhiên thời gian ban đầu chưa xuất hiện chướng ngại vật chim
        // t[100] : Mảng xử lý lưu trữ giá trị tọa độ chướng ngại vật
        // nt : Theo dõi số lượng chướng ngại vật có trong mảng t[]
        // count : Biến đếm dùng để random khoảng cách 2 chướng ngại vật (thời gian xuất hiện của chướng ngại vật tiếp theo)
        // ht[100] : Mảng lưu trữ hình dạng chướng ngại vật
        // Biến random để tăng tỷ lệ xuất hiện chướng ngại vật đặc biệt
        int t[100], nt = 0, count = 0, ht[100], a;
        int x = xdino, check = 2;
        // check=2 : chạy ở mặt đất
        // check=1 : nhảy lên
        // check=0 : đi xuống
        wall.Draw_Wall(width, height);
        character.Draw_Character(xdino, ydino, z);
        ground.Initialize_Terrain(width, height);
        ground.Draw_Terrain(z, width, height, ydat);
        int y = ydino;
        while (true)
        {
            // Khi screen bằng 0 thì random trong khoảng [1100; 1300] và gán cho screen và đổi màu nền thành trắng và màu chữ thành đen
            // Khi screen trong khoảng [500; 700] thì đổi màu nền thành đen và màu chữ thành trắng
            // Giảm screen qua mỗi vòng lặp chính của game để screen quay lại về 0 tạo thành một vòng lặp mới cho biến screen
            if (screen == 0)
            {
                screen = rand() % (1300 - 1100 + 1) + 1100;
                SetBackgroundColor(15);
                SetColor(0);
                system("cls");
                wall.Draw_Wall(width, height);
                character.Draw_Character(x, y, z);
                ground.Initialize_Terrain(width, height);
                ground.Draw_Terrain(z, width, height, ydat);
                set_background_black = rand() % (700 - 500 + 1) + 500;
            }
            if (screen == set_background_black)
            {
                SetBackgroundColor(0);
                SetColor(7);
                system("cls");
                wall.Draw_Wall(width, height);
                character.Draw_Character(x, y, z);
                ground.Initialize_Terrain(width, height);
                ground.Draw_Terrain(z, width, height, ydat);
            }
            notification.Level_Notification(e, width, height, language); // In thông báo mức độ trò chơi để thông báo cho người chơi
            gotoXY(10, 4);
            cout << "Score:" << score++; // Điểm số được tăng dần và in ra thông báo cho người chơi
            gotoXY(10, 3);
            // Kiểm tra nếu highestScore bằng score thì tăng highestScore theo score
            // Do score được tăng trước nên score lớn hơn highestScore 1 đơn vị nên ta sẽ phải so sánh như bên dưới
            if (highestScore == score - 1)
            {
                cout << "Highest Score:" << highestScore++;
            }
            else
            {
                cout << "Highest Score:" << highestScore - 1; // In ra điểm cao nhất khi score bé hơn highestScore
            }
            // Kiểm tra biến count để random khoảng cách chướng ngại vật và hình dáng chướng ngại vật
            // Giảm dần biến count qua mỗi vòng lặp để count dần dần trở về 0
            if (count == 0)
            {
                t[nt++] = width - 18;                // Vị trí (tọa độ x) xuất hiện cây truyền vào hàm di_chuyen_tree()
                count = rand() % (65 - 35 + 1) + 35; // count được random trong khoảng 35 đến 65
                if (score <= random_tree)
                {
                    // random chướng ngại vật từ 1 đến 6 trong mảng tree
                    ht[nt - 1] = rand() % (5 - 0 + 1) + 0;
                }
                else
                {
                    // random thêm chướng ngại vật hình chú chim bay qua (chướng ngại vật thứ 7 trong mảng tree)
                    // Cách xử lý để tăng tỷ lệ chướng ngại vật hình chú chim được xuất hiện
                    a = rand() % (2 - 0 + 1) + 0;
                    if (a == 0 || a == 2)
                    {
                        ht[nt - 1] = rand() % (6 - 0 + 1) + 0;
                    }
                    else
                    {
                        ht[nt - 1] = 6;
                    }
                }
            }
            if (check != 2)
            {
                character.Draw_Character(x, y, z);
            }
            tree.Move_Tree(t, nt, ht, width, height, ydat);
            // Kiểm tra va chạm và bắt game over
            if (Game_Over(x, y, t, nt, z, width, height, ydat) == true)
            {
                MessageBeep(MB_ICONASTERISK);
                break;
            }
            ground.Move_Terrain(z, width, height, ydat);
            // Kiểm tra người dùng nhấn phím để điều khiển nhân vật
            if (_kbhit())
            {
                char c = _getch();
                if (c == -32) // Phím mũi tên
                {
                    // Lọc xem người dùng nhấn mũi tên đi lên
                    c = _getch();
                    if (c == 72 && check == 2)
                    {
                        check = 1;
                        kt_jump = true;
                    }
                }
                else if (c == 32) // Phím cách
                {
                    if (c == 32 && check == 2)
                    {
                        check = 1;
                        kt_jump = true;
                    }
                }
                else if (c == 'p' || c == 'P') // Phím p hoặc P để tạm dừng
                {
                    if (language == 0)
                    {
                        gotoXY((width - 18) / 2, (height - 8) / 2);
                        cout << "TẠM DỪNG TRÒ CHƠI!";
                        gotoXY((width - 38) / 2, ((height - 8) / 2) + 1);
                        cout << "NHẤN PHÍM BẤT KỲ ĐỂ TIẾP TỤC TRÒ CHƠI!";
                    }
                    else if (language == 1)
                    {
                        gotoXY((width - 15) / 2, (height - 8) / 2);
                        cout << "PAUSE THE GAME!";
                        gotoXY((width - 35) / 2, ((height - 8) / 2) + 1);
                        cout << "PRESS ANY KEY TO CONTINUE THE GAME!";
                    }
                    c = _getch();
                    if (language == 0)
                    {
                        gotoXY((width - 18) / 2, (height - 8) / 2);
                        cout << "                  ";
                        gotoXY((width - 38) / 2, ((height - 8) / 2) + 1);
                        cout << "                                      ";
                    }
                    else if (language == 1)
                    {
                        gotoXY((width - 15) / 2, (height - 8) / 2);
                        cout << "               ";
                        gotoXY((width - 35) / 2, ((height - 8) / 2) + 1);
                        cout << "                                   ";
                    }
                    if (c == 72 && check == 2) // Lọc xem có phải người dùng nhấn phím mũi tên đi lên không
                    {
                        check = 1;
                        kt_jump = true;
                    }
                }
            }
            // Tạo chuyển động khủng long nhảy lên bằng cách giảm tọa độ y
            if (check == 1)
            {
                gotoXY(x, y + h + 1);
                cout << Space; // Xóa dữ liệu cũ bằng cách chèn khoảng trắng
                y--;
            }
            else if (check == 0) // Tạo chuyển động khủng long nhảy xuống bằng cách tăng tọa độ y
            {
                gotoXY(x, y);
                cout << Space; // Xóa dữ liệu cũ bằng cách chèn khoảng trắng
                y++;
                // In lại highestScore do khi nhân vật nhảy lên làm che mất điểm highestScore
                gotoXY(10, 3);
                cout << "Highest Score:" << highestScore - 1 << endl;
            }
            // Kiểm tra xem nhân vật đã nhảy đến độ cao tối đa chưa
            if (y == ydino - jump)
            {
                check = 0;
            }
            // Kiểm tra xem nhân vật đã chạm mặt đất sau khi hạ xuống chưa
            else if (y == ydino)
            {
                // Xử lý lỗi xung đột in kí tự mặt đất và chân khủng long
                if (check != 2)
                {
                    character.Draw_Character(x, y, z);
                }
                check = 2;
                kt_jump = false; // Gán thông báo nhân vật đang không nhảy
            }
            screen--; // Giảm screen qua mỗi vòng lặp
            count--;  // Giảm count qua mỗi vòng lặp
            Sleep(e); // Xử lý mức độ nhanh hay chậm của trò chơi qua việc nhập giá trị của e
        }
    }
    // Hàm kiểm tra va chạm để xử lý game over
    // Nếu va chạm thì return true
    // Nếu không va chạm thì return false
    // Hàm được gọi lại trong hàm over() để xử lý
    bool Collision_Detection(int xtree, int x, int y, int z, int width, int height, int ydat)
    {
        // Xử lý va chạm cho nhân vật khủng long
        if (z == 0)
        {
            // Xác định tọa độ va chạm của nhân vật khủng long và chướng ngại vật
            int xchan_trai = x + 3, xchan_phai = x + 6, ychan = y + 6, xtree_max = xtree + 7, ytree = ydat - 4, ytree_max = ydat;
            if ((xchan_phai >= xtree && xchan_phai <= xtree_max) || (xchan_trai >= xtree && xchan_trai <= xtree_max))
            {
                if (ychan >= ytree && ychan <= ytree_max)
                {
                    return true;
                }
            }
            return false;
        }
        // Xử lý va chạm cho nhân vật ngựa
        else if (z == 3)
        {
            // Xác định tọa độ va chạm của nhân vật ngựa và chướng ngại vật
            int xchan_trai = x + 2, xchan_phai = x + 7, ychan = y + 6, xtree_max = xtree + 7, ytree = ydat - 4, ytree_max = ydat;
            if ((xchan_phai >= xtree && xchan_phai <= xtree_max) || (xchan_trai >= xtree && xchan_trai <= xtree_max))
            {
                if (ychan >= ytree && ychan <= ytree_max)
                {
                    return true;
                }
            }
            return false;
        }
        // Xử lý va chạm cho các nhân vật còn lại (Kích thước các nhân vật còn lại giống nhau)
        else
        {
            // Xác định tọa độ va chạm của nhân vật và chướng ngại vật
            int xchan_trai = x + 2, xchan_phai = x + 5, ychan = y + 6, xtree_max = xtree + 7, ytree = ydat - 4, ytree_max = ydat;
            if ((xchan_phai >= xtree && xchan_phai <= xtree_max) || (xchan_trai >= xtree && xchan_trai <= xtree_max))
            {
                if (ychan >= ytree && ychan <= ytree_max)
                {
                    return true;
                }
            }
            return false;
        }
    }
    // Hàm xử lý game over được gọi trong hàm play()
    // Nếu phát hiện va chạm hàm sẽ trả về giá trị true cho hàm play() để xử lý và ngược lại
    bool Game_Over(int x, int y, int t[], int nt, int z, int width, int height, int ydat)
    {
        for (int i = 0; i < nt; i++)
        {
            if (Collision_Detection(t[i], x, y, z, width, height, ydat))
            {
                if (z == 0) // In ra nhân vật khủng long die trong mảng die[][]
                {
                    for (int a = 0; a < 2; a++)
                    {
                        gotoXY(x, y + a + 1);
                        cout << Die[z][a];
                    }
                }
                else if (z == 1) // In ra nhân vật thỏ die trong mảng die[][]
                {
                    for (int a = 0; a < 2; a++)
                    {
                        gotoXY(x, y + a + 4);
                        cout << Die[z][a];
                    }
                }
                else if (z == 2) // In ra nhân vật mèo die trong mảng die[6][2]
                {
                    for (int a = 0; a < 2; a++)
                    {
                        gotoXY(x, y + a + 3);
                        cout << Die[z][a];
                    }
                }
                else if (z == 3) // In ra nhân vật ngựa die trong mảng die[6][2]
                {
                    for (int a = 0; a < 2; a++)
                    {
                        gotoXY(x, y + a + 2);
                        cout << Die[z][a];
                    }
                }
                else if (z == 4) // In ra nhân vật gấu die trong mảng die[6][2]
                {
                    for (int a = 0; a < 2; a++)
                    {
                        gotoXY(x, y + a + 3);
                        cout << Die[z][a];
                    }
                }
                else // In ra nhân vật chim die trong mảng die[6][2]
                {
                    for (int a = 0; a < 2; a++)
                    {
                        gotoXY(x, y + a + 3);
                        cout << Die[z][a];
                    }
                }
                return true;
            }
        }
        return false;
    }
};
class User_Interface
{
private:
    Character character;
    Ground ground;
    Tree tree;
    Wall wall;
    Game game;
    Notification notification;

public:
    // Hàm in giao diện khi chọn mức độ
    void Level(int width, int height, int e, int language)
    {
        wall.Draw_Wall(width, height);
        if (e == 30)
        {
            if (language == 0)
            {
                gotoXY(10, 3);
                cout << "Mời bạn chọn mức độ:";
                gotoXY(10, 4);
                cout << "1. Dễ         (X)";
                gotoXY(10, 5);
                cout << "2. Trung bình ( )";
                gotoXY(10, 6);
                cout << "3. Khó        ( )";
                gotoXY(10, 7);
                cout << "Bạn hãy nhấn phím số tương ứng để chọn!";
                gotoXY(10, 9);
                cout << "Nhấn phím 'r' để quay lại menu hoặc nhấn phím 'esc' để thoát!";
            }
            else if (language == 1)
            {
                gotoXY(10, 3);
                cout << "Please choose the difficulty level:";
                gotoXY(10, 4);
                cout << "1. Easy       (X)";
                gotoXY(10, 5);
                cout << "2. Normal     ( )";
                gotoXY(10, 6);
                cout << "3. Hard       ( )";
                gotoXY(10, 7);
                cout << "Please press the corresponding number key to select!";
                gotoXY(10, 9);
                cout << "Press the 'r' key to return to the menu or press the 'esc' key to exit!";
            }
        }
        else if (e == 17)
        {
            if (language == 0)
            {
                gotoXY(10, 3);
                cout << "Mời bạn chọn mức độ:";
                gotoXY(10, 4);
                cout << "1. Dễ         ( )";
                gotoXY(10, 5);
                cout << "2. Trung bình (X)";
                gotoXY(10, 6);
                cout << "3. Khó        ( )";
                gotoXY(10, 7);
                cout << "Bạn hãy nhấn phím số tương ứng để chọn!";
                gotoXY(10, 9);
                cout << "Nhấn phím 'r' để quay lại menu hoặc nhấn phím 'esc' để thoát!";
            }
            else if (language == 1)
            {
                gotoXY(10, 3);
                cout << "Please choose the difficulty level:";
                gotoXY(10, 4);
                cout << "1. Easy       ( )";
                gotoXY(10, 5);
                cout << "2. Normal     (X)";
                gotoXY(10, 6);
                cout << "3. Hard       ( )";
                gotoXY(10, 7);
                cout << "Please press the corresponding number key to select!";
                gotoXY(10, 9);
                cout << "Press the 'r' key to return to the menu or press the 'esc' key to exit!";
            }
        }
        else if (e == 2)
        {
            if (language == 0)
            {
                gotoXY(10, 3);
                cout << "Mời bạn chọn mức độ:";
                gotoXY(10, 4);
                cout << "1. Dễ         ( )";
                gotoXY(10, 5);
                cout << "2. Trung bình ( )";
                gotoXY(10, 6);
                cout << "3. Khó        (X)";
                gotoXY(10, 7);
                cout << "Bạn hãy nhấn phím số tương ứng để chọn!";
                gotoXY(10, 9);
                cout << "Nhấn phím 'r' để quay lại menu hoặc nhấn phím 'esc' để thoát!";
            }
            else if (language == 1)
            {
                gotoXY(10, 3);
                cout << "Please choose the difficulty level:";
                gotoXY(10, 4);
                cout << "1. Easy       ( )";
                gotoXY(10, 5);
                cout << "2. Normal     ( )";
                gotoXY(10, 6);
                cout << "3. Hard       (X)";
                gotoXY(10, 7);
                cout << "Please press the corresponding number key to select!";
                gotoXY(10, 9);
                cout << "Press the 'r' key to return to the menu or press the 'esc' key to exit!";
            }
        }
    }
    // Hàm in giao diện chọn ngôn ngữ
    void Language(int width, int height, int language)
    {
        wall.Draw_Wall(width, height);
        if (language == 0)
        {
            gotoXY(10, 3);
            cout << "Mời bạn chọn ngôn ngữ:";
            gotoXY(10, 4);
            cout << "1. Tiếng Việt (X)";
            gotoXY(10, 5);
            cout << "2. Tiếng Anh  ( )";
            gotoXY(10, 6);
            cout << "Bạn hãy nhấn phím số tương ứng để chọn!";
            gotoXY(10, 8);
            cout << "Nhấn phím 'r' để quay lại menu hoặc nhấn phím 'esc' để thoát!";
        }
        else if (language == 1)
        {
            gotoXY(10, 3);
            cout << "Please choose your language:";
            gotoXY(10, 4);
            cout << "1. Vietnamese ( )";
            gotoXY(10, 5);
            cout << "2. English    (X)";
            gotoXY(10, 6);
            cout << "Please press the corresponding number key to select!";
            gotoXY(10, 8);
            cout << "Press the 'r' key to return to the menu or press the 'esc' key to exit!";
        }
    }
    // Hàm vẽ giao diện menu và xử lý các cài đặt của game thông qua tham chiếu biến e và z
    // Biến e dùng để chọn mức độ trò chơi
    // Biến z dùng để chọn nhân vật
    bool Menu(int &e, int &z, int &language, int width, int height, int ydino, int ydat)
    {
        char a, b, c, d, f, s;
        do
        {
            getTerminalSize(width, height);
            ydino = height - 12;
            ydat = height - 12 + h;
            kt_jump = false;
            // Vẽ giao diện menu
            wall.Draw_Wall(width, height);
            character.Draw_Character(xdino, ydino, z);
            tree.Draw_Tree(width - 35, 0, width, height, ydat);
            ground.Initialize_Terrain(width, height);
            ground.Draw_Terrain(z, width, height, ydat);
            if (language == 0)
            {
                gotoXY(10, 3);
                cout << "MENU:";
                gotoXY(10, 4);
                cout << "~~~~~~~~~~~~~~~~~~~~~";
                gotoXY(10, 5);
                cout << "1. Bắt đầu chơi";
                gotoXY(10, 6);
                cout << "2. Hướng dẫn chơi";
                gotoXY(10, 7);
                cout << "3. Nhân vật";
                if (e == 30)
                {
                    gotoXY(10, 8);
                    cout << "4. Mức độ: Dễ";
                }
                else if (e == 17)
                {
                    gotoXY(10, 8);
                    cout << "4. Mức độ: Trung bình";
                }
                else if (e == 2)
                {
                    gotoXY(10, 8);
                    cout << "4. Mức độ: Khó";
                }
                gotoXY(10, 9);
                cout << "5. Ngôn ngữ: Tiếng Việt";
                gotoXY(10, 10);
                cout << "6. Thoát trò chơi";
                gotoXY(10, 11);
                cout << "~~~~~~~~~~~~~~~~~~~~~";
                gotoXY(10, 12);
                cout << "Mời bạn nhấn phím số tương ứng để chọn!";
            }
            else if (language == 1)
            {
                gotoXY(10, 3);
                cout << "MENU:";
                gotoXY(10, 4);
                cout << "~~~~~~~~~~~~~~~~~~~~~";
                gotoXY(10, 5);
                cout << "1. Start playing";
                gotoXY(10, 6);
                cout << "2. Instructions";
                gotoXY(10, 7);
                cout << "3. Character";
                if (e == 30)
                {
                    gotoXY(10, 8);
                    cout << "4. Difficulty: Easy";
                }
                else if (e == 17)
                {
                    gotoXY(10, 8);
                    cout << "4. Difficulty: Normal";
                }
                else if (e == 2)
                {
                    gotoXY(10, 8);
                    cout << "4. Difficulty: Hard";
                }
                gotoXY(10, 9);
                cout << "5. Language: English";
                gotoXY(10, 10);
                cout << "6. Exit the game";
                gotoXY(10, 11);
                cout << "~~~~~~~~~~~~~~~~~~~~~";
                gotoXY(10, 12);
                cout << "Please press the corresponding number key to select!";
            }
            ShowCur(0);
            a = _getch();
            if (a == '1' || a == 32 || a == -32) // Bắt đầu chơi
            {
                if (a == -32)
                {
                    a = _getch();
                    if (a == 72) // Kiểm tra xem có phải dấu mũi tên đi lên không
                    {
                        system("cls");
                        break;
                    }
                    else
                    {
                        MessageBeep(MB_ICONASTERISK); // Tạo tiếng thông báo lỗi
                        if (language == 0)
                        {
                            flashText("Giá trị không hợp lệ. Vui lòng nhập lại!", 1, 10, 12); // Nhấp nháy thông báo lỗi
                            gotoXY(10, 12);
                            cout << "Giá trị không hợp lệ. Vui lòng nhập lại!";
                        }
                        else if (language == 1)
                        {
                            flashText("Invalid value. Please re-enter!", 1, 10, 12); // Nhấp nháy thông báo lỗi
                            gotoXY(10, 12);
                            cout << "Invalid value. Please re-enter!";
                        }
                        continue;
                    }
                }
                else
                {
                    system("cls");
                    getTerminalSize(width, height);
                    ydino = height - 12;
                    ydat = height - 12 + h;
                    wall.Draw_Wall(width, height);
                    character.Draw_Character(xdino, ydino, z);
                    tree.Draw_Tree(width - 35, 0, width, height, ydat);
                    ground.Initialize_Terrain(width, height);
                    ground.Draw_Terrain(z, width, height, ydat);
                    notification.Level_Notification(e, width, height, language);
                    if (language == 0)
                    {
                        gotoXY((width - 53) / 2, (height - 8) / 2);
                        cout << "BẠN ĐÃ SẴN SÀNG! NHẤN PHÍM BẤT KỲ ĐỂ BẮT ĐẦU TRÒ CHƠI";
                        gotoXY((width - 61) / 2, ((height - 8) / 2) + 1);
                        cout << "NHẤN PHÍM 'R' ĐỂ QUAY LẠI MENU HOẶC NHẤN PHÍM 'ESC' ĐỂ THOÁT!";
                    }
                    else if (language == 1)
                    {
                        gotoXY((width - 45) / 2, (height - 8) / 2);
                        cout << "YOU'RE READY! PRESS ANY KEY TO START THE GAME";
                        gotoXY((width - 55) / 2, ((height - 8) / 2) + 1);
                        cout << "PRESS 'R' TO RETURN TO THE MENU OR PRESS 'ESC' TO QUIT!";
                    }
                    ShowCur(0);
                    d = _getch();
                    if (d == 27)
                    {
                        return false;
                    }
                    else if (d == 'r' || d == 'R')
                    {
                        system("cls");
                        break;
                    }
                    system("cls");
                    do
                    {
                        getTerminalSize(width, height);
                        ydino = height - 12;
                        ydat = height - 12 + h;
                        srand(time(NULL));
                        ShowCur(0);
                        game.Play(e, z, width, height, ydino, ydat, language);
                        if (language == 0)
                        {
                            gotoXY((width - 10) / 2, (height - 10) / 2);
                            cout << "GAME OVER!";
                            gotoXY((width - 29) / 2, ((height - 10) / 2) + 1);
                            cout << "NHẤN PHÍM BẤT KỲ ĐỂ CHƠI LẠI!";
                            gotoXY((width - 61) / 2, ((height - 10) / 2) + 2);
                            cout << "NHẤN PHÍM 'R' ĐỂ QUAY LẠI MENU HOẶC NHẤN PHÍM 'ESC' ĐỂ THOÁT!";
                        }
                        else if (language == 1)
                        {
                            gotoXY((width - 10) / 2, (height - 10) / 2);
                            cout << "GAME OVER!";
                            gotoXY((width - 28) / 2, ((height - 10) / 2) + 1);
                            cout << "PRESS ANY KEY TO PLAY AGAIN!";
                            gotoXY((width - 55) / 2, ((height - 10) / 2) + 2);
                            cout << "PRESS 'R' TO RETURN TO THE MENU OR PRESS 'ESC' TO QUIT!";
                        }
                        s = _getch();
                        if (s == 27)
                        {
                            return false;
                        }
                        else if (s == 'r' || s == 'R')
                        {
                            system("cls");
                            break;
                        }
                        system("cls");
                        // In lại highestScore sau khi xóa màn hình để chơi ván mới
                        gotoXY(10, 3);
                        cout << "Highest Score:" << highestScore - 1 << endl;
                    } while (true);
                    highestScore = 0; // High Score quay lại bằng 0 khi người dùng thoát trò chơi
                }
            }
            else if (a == '2') // Hướng dẫn chơi
            {
                system("cls");
                do
                {
                    getTerminalSize(width, height);
                    wall.Draw_Wall(width, height);
                    gotoXY(0, 0);
                    cout << width << "❤️" << height;
                    if (language == 0)
                    {
                        gotoXY(10, 3);
                        cout << "Hướng dẫn chơi:";
                        gotoXY(10, 4);
                        cout << "-Trước khi bắt đầu chơi, bạn hãy chọn mức độ phù hợp với bạn.";
                        gotoXY(10, 5);
                        cout << "-Nhấn phím space hoặc phím đi lên để nhân vật của bạn nhảy lên tránh chướng ngại vật, bạn có thể";
                        gotoXY(10, 6);
                        cout << " nhấn phím p để tạm dừng trò chơi và nhấn phím bất kỳ để tiếp tục trò chơi.";
                        gotoXY(10, 7);
                        cout << "-Nhân vật của bạn sẽ chạy không ngừng nghỉ, bạn hãy cố gắng để nhân vật của bạn đi xa hơn và bạn sẽ";
                        gotoXY(10, 8);
                        cout << " đạt được điểm số cao hơn.";
                        gotoXY(10, 9);
                        cout << "-Bạn có thể nhấn phím r để quay lại menu hoặc nhấn phím esc để thoát trong trò chơi này!";
                        gotoXY(10, 11);
                        cout << "Nhấn phím 'r' để quay lại menu!";
                        gotoXY(10, 12);
                        cout << "Nhấn phím 'esc' để thoát!";
                    }
                    else if (language == 1)
                    {
                        gotoXY(10, 3);
                        cout << "Instructions:";
                        gotoXY(10, 4);
                        cout << "-Before starting the game, please choose the difficulty level that suits you.";
                        gotoXY(10, 5);
                        cout << "-Press the spacebar or the up arrow key to make your character jump and avoid obstacles. You can";
                        gotoXY(10, 6);
                        cout << " press the 'p' key to pause the game and press any key to resume playing.";
                        gotoXY(10, 7);
                        cout << "-Your character will keep running nonstop. Try to make your character go further and you will";
                        gotoXY(10, 8);
                        cout << " achieve a higher score.";
                        gotoXY(10, 9);
                        cout << "-You can press the 'r' key to return to the menu or press the 'esc' key to exit the game!";
                        gotoXY(10, 11);
                        cout << "Press the 'r' key to return to the menu!";
                        gotoXY(10, 12);
                        cout << "Press the 'esc' key to exit!";
                    }
                    ShowCur(0);
                    b = _getch();
                    if (b == 27)
                    {
                        return false;
                    }
                    else if (b == 'r' || b == 'R')
                    {
                        system("cls");
                        break;
                    }
                    else
                    {
                        MessageBeep(MB_ICONASTERISK); // Tạo tiếng thông báo lỗi
                        if (language == 0)
                        {
                            flashText("Giá trị không hợp lệ. Vui lòng nhập lại!", 1, 10, 13); // Nhấp nháy thông báo lỗi
                            gotoXY(10, 13);
                            cout << "Giá trị không hợp lệ. Vui lòng nhập lại!";
                        }
                        else if (language == 1)
                        {
                            flashText("Invalid value. Please re-enter!", 1, 10, 13); // Nhấp nháy thông báo lỗi
                            gotoXY(10, 13);
                            cout << "Invalid value. Please re-enter!";
                        }
                    }
                } while (true);
                continue;
            }
            else if (a == '3') // Chọn nhân vật
            {
                system("cls");
                do
                {
                    getTerminalSize(width, height);
                    wall.Draw_Wall(width, height);
                    if (language == 0)
                    {
                        gotoXY(10, 3);
                        cout << "Mời bạn lựa chọn nhân vật";
                        gotoXY(10, 4);
                        cout << "Bạn hãy nhấn phím số tương ứng để chọn";
                        gotoXY(10, 5);
                        cout << "Nhấn phím 'r' để quay lại menu hoặc nhấn phím 'esc' để thoát!";
                        if (z == 0)
                        {
                            gotoXY((width / 4) - 17 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Khủng long (X)";
                            gotoXY((width / 2) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Thỏ ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Mèo ( )";
                            gotoXY((width / 4) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Ngựa ( )";
                            gotoXY((width / 2) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Gấu ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Chim ( )";
                        }
                        else if (z == 1)
                        {
                            gotoXY((width / 4) - 17 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Khủng long ( )";
                            gotoXY((width / 2) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Thỏ (X)";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Mèo ( )";
                            gotoXY((width / 4) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Ngựa ( )";
                            gotoXY((width / 2) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Gấu ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Chim ( )";
                        }
                        else if (z == 2)
                        {
                            gotoXY((width / 4) - 17 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Khủng long ( )";
                            gotoXY((width / 2) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Thỏ ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Mèo (X)";
                            gotoXY((width / 4) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Ngựa ( )";
                            gotoXY((width / 2) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Gấu ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Chim ( )";
                        }
                        else if (z == 3)
                        {
                            gotoXY((width / 4) - 17 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Khủng long ( )";
                            gotoXY((width / 2) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Thỏ ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Mèo ( )";
                            gotoXY((width / 4) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Ngựa (X)";
                            gotoXY((width / 2) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Gấu ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Chim ( )";
                        }
                        else if (z == 4)
                        {
                            gotoXY((width / 4) - 17 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Khủng long ( )";
                            gotoXY((width / 2) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Thỏ ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Mèo ( )";
                            gotoXY((width / 4) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Ngựa ( )";
                            gotoXY((width / 2) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Gấu (X)";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Chim ( )";
                        }
                        else
                        {
                            gotoXY((width / 4) - 17 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Khủng long ( )";
                            gotoXY((width / 2) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Thỏ ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Mèo ( )";
                            gotoXY((width / 4) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Ngựa ( )";
                            gotoXY((width / 2) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Gấu ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Chim (X)";
                        }
                    }
                    else if (language == 1)
                    {
                        gotoXY(10, 3);
                        cout << "Please choose a character";
                        gotoXY(10, 4);
                        cout << "Please press the corresponding number key to select";
                        gotoXY(10, 5);
                        cout << "Press the 'r' key to return to the menu or press the 'esc' key to exit!";
                        if (z == 0)
                        {
                            gotoXY((width / 4) - 15 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Dinosaur (X)";
                            gotoXY((width / 2) - 13 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Rabbit ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Cat ( )";
                            gotoXY((width / 4) - 12 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Horse ( )";
                            gotoXY((width / 2) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Bear ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Bird ( )";
                        }
                        else if (z == 1)
                        {
                            gotoXY((width / 4) - 15 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Dinosaur ( )";
                            gotoXY((width / 2) - 13 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Rabbit (X)";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Cat ( )";
                            gotoXY((width / 4) - 12 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Horse ( )";
                            gotoXY((width / 2) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Bear ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Bird ( )";
                        }
                        else if (z == 2)
                        {
                            gotoXY((width / 4) - 15 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Dinosaur ( )";
                            gotoXY((width / 2) - 13 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Rabbit ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Cat (X)";
                            gotoXY((width / 4) - 12 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Horse ( )";
                            gotoXY((width / 2) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Bear ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Bird ( )";
                        }
                        else if (z == 3)
                        {
                            gotoXY((width / 4) - 15 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Dinosaur ( )";
                            gotoXY((width / 2) - 13 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Rabbit ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Cat ( )";
                            gotoXY((width / 4) - 12 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Horse (X)";
                            gotoXY((width / 2) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Bear ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Bird ( )";
                        }
                        else if (z == 4)
                        {
                            gotoXY((width / 4) - 15 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Dinosaur ( )";
                            gotoXY((width / 2) - 13 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Rabbit ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Cat ( )";
                            gotoXY((width / 4) - 12 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Horse ( )";
                            gotoXY((width / 2) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Bear (X)";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Bird ( )";
                        }
                        else
                        {
                            gotoXY((width / 4) - 15 / 2, 8 + ((height - 30) / 2));
                            cout << "1. Dinosaur ( )";
                            gotoXY((width / 2) - 13 / 2, 8 + ((height - 30) / 2));
                            cout << "2. Rabbit ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 8 + ((height - 30) / 2));
                            cout << "3. Cat ( )";
                            gotoXY((width / 4) - 12 / 2, 18 + ((height - 30) / 2));
                            cout << "4. Horse ( )";
                            gotoXY((width / 2) - 11 / 2, 18 + ((height - 30) / 2));
                            cout << "5. Bear ( )";
                            gotoXY((width * 3 / 4) - 10 / 2, 18 + ((height - 30) / 2));
                            cout << "6. Bird (X)";
                        }
                    }
                    character.Draw_Dinosaur(width, height);
                    character.Draw_Rabbit(width, height);
                    character.Draw_Cat(width, height);
                    character.Draw_Horse(width, height);
                    character.Draw_Bear(width, height);
                    character.Draw_Bird(width, height);
                    c = _getch();
                    // Gán nhân vật đã chọn để in ra màn hình
                    if (c == '1')
                    {
                        z = 0;
                    }
                    else if (c == '2')
                    {
                        z = 1;
                    }
                    else if (c == '3')
                    {
                        z = 2;
                    }
                    else if (c == '4')
                    {
                        z = 3;
                    }
                    else if (c == '5')
                    {
                        z = 4;
                    }
                    else if (c == '6')
                    {
                        z = 5;
                    }
                    else if (c == 'r' || c == 'R')
                    {
                        break;
                    }
                    else if (c == 27)
                    {
                        return false;
                    }
                    else
                    {
                        MessageBeep(MB_ICONASTERISK); // Tạo tiếng thông báo lỗi
                        if (language == 0)
                        {
                            flashText("Giá trị không hợp lệ. Vui lòng nhập lại!", 1, 10, 6); // Nhấp nháy thông báo lỗi
                            gotoXY(10, 6);
                            cout << "Giá trị không hợp lệ. Vui lòng nhập lại!";
                        }
                        else if (language == 1)
                        {
                            flashText("Invalid value. Please re-enter!", 1, 10, 6); // Nhấp nháy thông báo lỗi
                            gotoXY(10, 6);
                            cout << "Invalid value. Please re-enter!";
                        }
                    }
                } while (true);
                system("cls");
                continue;
            }
            else if (a == '4') // Chọn mức độ
            {
                system("cls");
                do
                {
                    getTerminalSize(width, height);
                    Level(width, height, e, language);
                    ShowCur(0);
                    d = _getch();
                    if (d == 27)
                    {
                        return false;
                    }
                    else if (d == 'r' || d == 'R')
                    {
                        break;
                    }
                    else if (d == '1')
                    {
                        e = 30;
                        continue;
                    }
                    else if (d == '2')
                    {
                        e = 17;
                        continue;
                    }
                    else if (d == '3')
                    {
                        e = 2;
                        continue;
                    }
                    else
                    {
                        MessageBeep(MB_ICONASTERISK); // Tạo tiếng thông báo lỗi
                        if (language == 0)
                        {
                            flashText("Giá trị không hợp lệ. Vui lòng nhập lại!", 1, 10, 10); // Nhấp nháy thông báo lỗi
                            gotoXY(10, 10);
                            cout << "Giá trị không hợp lệ. Vui lòng nhập lại!";
                        }
                        else if (language == 1)
                        {
                            flashText("Invalid value. Please re-enter!", 1, 10, 10); // Nhấp nháy thông báo lỗi
                            gotoXY(10, 10);
                            cout << "Invalid value. Please re-enter!";
                        }
                    }
                } while (true);
                system("cls");
                continue;
            }
            else if (a == '5')
            {
                system("cls");
                do
                {
                    getTerminalSize(width, height);
                    Language(width, height, language);
                    ShowCur(0);
                    f = _getch();
                    if (f == 27)
                    {
                        return false;
                    }
                    else if (f == 'r' || f == 'R')
                    {
                        break;
                    }
                    else if (f == '1')
                    {
                        language = 0;
                        system("cls");
                        continue;
                    }
                    else if (f == '2')
                    {
                        language = 1;
                        system("cls");
                        continue;
                    }
                    else
                    {
                        if (language == 0)
                        {
                            MessageBeep(MB_ICONASTERISK);                                    // Tạo tiếng thông báo lỗi
                            flashText("Giá trị không hợp lệ. Vui lòng nhập lại!", 1, 10, 9); // Nhấp nháy thông báo lỗi
                            gotoXY(10, 9);
                            cout << "Giá trị không hợp lệ. Vui lòng nhập lại!";
                        }
                        else if (language == 1)
                        {
                            MessageBeep(MB_ICONASTERISK);                           // Tạo tiếng thông báo lỗi
                            flashText("Invalid value. Please re-enter!", 1, 10, 9); // Nhấp nháy thông báo lỗi
                            gotoXY(10, 9);
                            cout << "Invalid value. Please re-enter!";
                        }
                    }
                } while (true);
                system("cls");
                continue;
            }
            else if (a == '6' || a == 27) // Thoát trò chơi
            {
                return false;
            }
            else
            {
                MessageBeep(MB_ICONASTERISK); // Tạo tiếng Thông báo lỗi
                if (language == 0)
                {
                    flashText("Giá trị không hợp lệ. Vui lòng nhập lại!", 1, 10, 12); // Nhấp nháy thông báo lỗi
                    gotoXY(10, 13);
                    cout << "Giá trị không hợp lệ. Vui lòng nhập lại!";
                }
                else if (language == 1)
                {
                    flashText("Invalid value. Please re-enter!", 1, 10, 12); // Nhấp nháy thông báo lỗi
                    gotoXY(10, 13);
                    cout << "Invalid value. Please re-enter!";
                }
            }
        } while (true);
        return (true);
    }
};
int main()
{
    // Khai báo biến lấy kích thước cửa sổ terminal để dùng cho việc thay đổi kích thước màn hình trò chơi
    int width, height;               // Hai biến này sẽ được truyền vào những hàm con liên quan đến giao diện trò chơi
    int ydino, ydat;                 // Khai báo biến tọa độ y lần lượt của nhân vật và mặt đất
    int e = 17, z = 0, language = 0; // Mặc định trò chơi là mức độ trung bình và nhân vật khủng long được định nghĩa lần lượt bởi biến e và z
    SetConsoleOutputCP(CP_UTF8);     // Lấy font chữ tiếng Việt khi chạy chương trình tại cửa sổ terminal
    User_Interface ui;
    do
    {
        getTerminalSize(width, height); // Gọi hàm lấy kích thước cửa sổ terminal trong thư viện
        ydino = height - 12;
        ydat = height - 12 + h;
        // Vẽ giao diện cho trò chơi
        SetBackgroundColor(15);
        SetColor(0);
        system("cls");
        if (!ui.Menu(e, z, language, width, height, ydino, ydat))
        {
            return 0;
        }
    } while (true);
    return 0;
}