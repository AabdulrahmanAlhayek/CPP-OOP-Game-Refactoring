#include "clsStonePaperScissors.h"
#include <iostream>
using namespace std;

int main()
{
    // تهيئة الأرقام العشوائية مرة واحدة عند انطلاق البرنامج
    srand((unsigned)time(NULL));

    //تشغيل اللعبة
    clsStonePaperScissors::StartGame();

    return 0;
}
