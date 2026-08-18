#include "pwderr.h"
#include "ui_pwderr.h"


pwdErr::pwdErr(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::pwdErr)
{
    ui->setupUi(this);

    //设置退出该窗口时不退出主程序  子窗口关闭不影响主界面
    setAttribute(Qt::WA_QuitOnClose, false); //“用户关闭这个窗口时，程序不退出，回到主界面继续运行。”
}

pwdErr::~pwdErr()
{
    delete ui;
}

void pwdErr::on_pushButton_2_clicked()
{


}

