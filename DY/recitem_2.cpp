#include "recitem_2.h"
#include "ui_h/ui_recitem_2.h"



#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <QResizeEvent>

RecItem_2::RecItem_2(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RecItem_2)
{
    ui->setupUi(this);





    // 如果不加这行会导致 布局正反馈死锁。QT会认为这个控件最小就这么大了
    // ui->label_pixmap->setSizePolicy(
    //     QSizePolicy::Ignored,
    //     QSizePolicy::Ignored
    //     );
    // ui->label_pixmap->installEventFilter(this);
    // ui->label_pixmap->setMouseTracking(true);



    // ui->widget_pix->installEventFilter(this);
     ui->widget_pix->setMouseTracking(true);
    m_animation = new QPropertyAnimation(this,"currentStretch",this);
    m_animation->setDuration(300);
    m_animation->setEasingCurve(QEasingCurve::Type::Linear);

    connect(m_animation,&QPropertyAnimation::valueChanged,this,[=](QVariant value)
            {
        emit currentStretchChanged(this,value.toReal(),m_row);
    });





}

RecItem_2::~RecItem_2()
{
    delete ui;
}

void RecItem_2::setImage(QPixmap pix)
{

  //   if(pix.isNull()) return;
  //   int w = ui->label_pixmap->width();
  //   int h = ui->label_pixmap->height();

  //   this->m_img = pix;
  // //  qDebug()<<"w:"<<w<<"h:"<<h;
  //   ui->label_pixmap->setPixmap(Global::CreateCreateRadiusboorder(this->m_img,w,h,10));

  //   ui->label_pixmap->setAlignment(Qt::AlignCenter);

}

void RecItem_2::setTitle(QString title)
{
    if(title.isNull()) return;
    this->m_title = title;
    int imgW = ui->widget_pix->width();
    if (imgW <= 0) return;

    QFont font = ui->label_title->font();
    QFontMetrics fm(font);

    //  一行可用宽度（减去 padding）
    int padding = 15;
    int usableWidth = imgW - padding * 2;

    //  显示为 1 行
    QString elided = fm.elidedText(
        m_title,
        Qt::ElideRight,  //省略号出现在文本末尾
        usableWidth
        );

    ui->label_title->setText(elided);

   // qDebug()<<ui->label_title->text();

    ui->label_title->setText(elided);
}

void RecItem_2::setText(QString text)
{
    if(text.isNull()) return;
    this->m_text = text;
    int imgW = ui->widget_pix->width();

    if(imgW<=0) return;

    QFont font(ui->label_Text->font());

    QFontMetrics fm(font);

    int padding = 15 ;
    int usebleWidth = imgW - padding *2 ;


    QString elided = fm.elidedText(this->m_text,Qt::ElideRight,usebleWidth); // 文本在usebleWidth宽度显示，多的文字省略

    ui->label_Text->setText(elided);

}

void RecItem_2::setOriginalImage(QPixmap pix)
{
    m_originalImage = pix;
    m_originalSize = pix.size();

    // 让 paintEvent 重新走缩放逻辑
    m_cacheImage = QPixmap();
    m_cacheSize = QSize(0, 0);

    update();
}

void RecItem_2::setHoverOriginalImage(QPixmap pix)
{
    m_originalImage_hover = pix;
    m_originalSize_hover = pix.size();

    // 让 paintEvent 重新走缩放逻辑
    m_cacheImage = QPixmap();
    m_cacheSize = QSize(0, 0);

}

qreal RecItem_2::currentStretch()
{
    return this->m_currentStretch;
}

void RecItem_2::setCurrentStretch(qreal stretch)
{
    this->m_currentStretch = stretch;

    updateGeometry();//提示qt 占的空间变了   update() 提示qt 重画
}

void RecItem_2::setTargetStretch(qreal stretch)
{
    if(m_animation->state() == QAbstractAnimation::State::Running)
    {
        m_animation->stop();
    }
    m_animation->setStartValue(this->m_currentStretch);
    m_animation->setEndValue(stretch);
    m_animation->start();
}

void RecItem_2::setRow(quint8 row)
{
    this->m_row = row;
}

void RecItem_2::setCol(quint8 col)
{
    this->m_col = col;
}

quint8 RecItem_2::getRow()
{
    return this->m_row;
}

quint8 RecItem_2::getCol()
{
    return this->m_col;
}

void RecItem_2::resizeEvent(QResizeEvent *event)
{

   // qDebug()<<"In resize";





    //qDebug()<<"recsize:"<<this->size();
   // this->setFixedHeight(this->width()/0.53);

    if(m_title.size()>0)
    setTitle(this->m_title);
    if(m_text.size()>0)
    setText(this->m_text);

    if(event->oldSize() != event->size())
    {
        m_cacheImage = QPixmap();
        m_cacheSize = QSize(0,0);
    }

    return QWidget::resizeEvent(event);

}

void RecItem_2::showEvent(QShowEvent *event)
{

   // qDebug()<<"In showEvent";

   QWidget::showEvent(event);

}

void RecItem_2::enterEvent(QEnterEvent *event)
{
    emit hovered(this);
    QWidget::enterEvent(event);
}

void RecItem_2::leaveEvent(QEvent *event)
{
    emit leaved(this);
    QWidget::leaveEvent(event);
}

// bool RecItem_2::eventFilter(QObject *w, QEvent *e)
// {
//     if(w==ui->widget_pix)
//     {
//         if(e->type() == QEvent::Enter)
//         {


//             /*
//             特性	       rect()  	  geometry()
//             坐标系统	   相对于自身	  相对于父部件
//             原点	总是    0, 0)	  在父部件坐标系中的位置
//                     */

//             emit hovered(this);


//           //  qDebug()<<"In mmouse enter";
//         }
//         else if(e->type() == QEvent::Leave)
//         {

//             emit leaved(this);
//             //qDebug()<<"In mouse Leave";
//         }
//     }
// }

void RecItem_2::paintEvent(QPaintEvent *event)
{
    int w = this->width();
    int h = this->height()-ui->widget_2->height();


    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing);

    QPainterPath path;
    path.addRoundedRect(0,0,w,h,10,10);
    painter.setClipPath(path);

    painter.fillRect(0,0,w,h,QColor(150,150,150,100));


    if(w<h) //竖屏
    {
        if(!m_originalImage.isNull())
        {
            if(m_cacheSize!=QSize(w,h))
            {

                qreal imgAspectRatio = (qreal)m_originalSize.width()/m_originalSize.height(); //图片的原始宽高比
                qreal cardAspectRatio = (qreal)w/h; //卡片 宽高比

                QSize  ZoomSize;
                if(imgAspectRatio>cardAspectRatio)
                {
                    ZoomSize = QSize(h*imgAspectRatio,h);
                }
                else
                {
                    ZoomSize = QSize(w,w/imgAspectRatio);
                }

                m_cacheSize = QSize(w,h);

                m_cacheImage = m_originalImage.scaled(ZoomSize,Qt::KeepAspectRatio,Qt::SmoothTransformation);

            }

        }
    }
    else // 鼠标悬停
    {
        if(!m_originalImage_hover.isNull())
        {
            if(m_cacheSize != QSize(w,h))
            {
                qreal imgAspectRatio = (qreal)m_originalSize_hover.width()/m_originalSize_hover.height(); //图片的原始宽高比
                qreal cardAspectRatio = (qreal)w/h; //卡片 宽高比

                QSize  ZoomSize;
                if(imgAspectRatio>cardAspectRatio)
                {
                    ZoomSize = QSize(h*imgAspectRatio,h);
                }
                else
                {
                    ZoomSize = QSize(w,w/imgAspectRatio);
                }

                m_cacheSize = QSize(w,h);
                m_cacheImage = m_originalImage_hover.scaled(ZoomSize,Qt::KeepAspectRatio,Qt::SmoothTransformation);

            }
        }
    }

    int imgX = (w-m_cacheImage.width())/2;
    int imgY = (h-m_cacheImage.height())/2;

    painter.drawPixmap(imgX,imgY,m_cacheImage);





}
