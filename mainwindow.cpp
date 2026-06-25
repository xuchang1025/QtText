#include "mainwindow.h"



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)

{
    m_textEdit = new QTextEdit(this);
    setCentralWidget(m_textEdit);

    QMenu *fileMenu = menuBar()->addMenu("文件(&F)");

    fileMenu->addAction("新建(&N)", this, &MainWindow::onNewFile, QKeySequence::New);
    fileMenu->addAction("打开(&O)...", this, &MainWindow::onOpenFile, QKeySequence::Open);
    fileMenu->addAction("保存(&S)", this, &MainWindow::onSaveFile, QKeySequence::Save);
    fileMenu->addSeparator();
    fileMenu->addAction("退出(&X)", this, &QWidget::close, QKeySequence::Quit);
    //从现在看来 这个大写的字母应该是对应操作的缩写 文件file 新建new ...
    //但是参数还是需要解释一下

    QToolBar*toolbar = addToolBar("文件");
    toolbar->addAction("新建",this,&MainWindow::onNewFile);
    toolbar->addAction("打开",this,&MainWindow::onOpenFile);
    toolbar->addAction("保存",this,&MainWindow::onSaveFile);

    statusBar()->showMessage("就位");


    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,&MainWindow::onAutoSave);
    timer->start(30000);

    loadSettings();
    loadContent();

    setWindowTitle("便签 - 未命名");


}

MainWindow::~MainWindow(){}

//功能实现
void MainWindow::onNewFile(){
    if(!m_textEdit->document()->isEmpty()){
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this,"便签","当前内容未保存，是否保存"),
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel;

        if(reply == QMessageBox::Yes){
        onSaveFile();
        }else if(reply == QMessageBox::No){
            return;
        }

}

    m_textEdit->clear();
m_currentFilePath.clear();
    setWindowTitle("便签 - 未命名");
statusBar()->showMessage("新建文件",2000);

}

void MainWindow::onOpenFile()
{
    QString filepath = QFileDialog::getOpenFileName(
        this,
        "打开文件",
        QDir::homePath(),
        "文本文件（*.txt）;;所有文件（*）"
        );
    if(!filepath.isEmpty())return;

    QFile file(filepath);
    if(file.open(QIODevice::ReadOnly | QIODevice::Text)){
        QMessageBox::warning(this,"错误","无法打开该文件");
            return;
    }

    QTextStream in(&file);
    m_textEdit->setPlainText(in.readAll()); //这里用的函数给我解释下 我目前判断是判断只读还是读写的
    file.close();

    m_currentFilePath = filepath;
    setWindowTitle(QString("便签- %1" ).arg(QFileInfo(filepath).filePath()));//夺命连环取啊
    statusBar()->showMessage("已打开：" + filepath,3000);

}
void MainWindow::onSaveFile()
{
    if(m_currentFilePath.isEmpty()){
        QString filepath = QFileDialog::getSaveFileName(
            this,
            "保存文件",
            QDir::homePath() + "/未命名.txt",
            "文本文件（*.txt）"
            );
        if(filepath.isEmpty())return;
        m_currentFilePath = filepath;
    }
    QFile file(m_currentFilePath);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QMessageBox::warning(this,"错误","无法保存文件！");
        return;
    }//由此可以总结 打开 保存 功能的实现 框架是类似的 都是判断路径 然后执行操作
    QTextStream out(&file);
    out<<m_textEdit->toPlainText();
    file.close();

    setWindowTitle(QString("便签 - %1").arg(QFileInfo(m_currentFilePath).fileName()));
    statusBar()->showMessage("已保存：" + m_currentFilePath,3000);

}

void MainWindow::onAutoSave()
{
    if(m_textEdit->document()->isEmpty())return;

    if(m_currentFilePath.isEmpty()){
        m_currentFilePath = QDir::homePath() + "便签-自动保存.txt";
    }

    QFile file(m_currentFilePath);
    if(file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QTextStream out(&file);
        out<<m_textEdit->toPlainText();
        file.close();
        statusBar()->showMessage("自动保存成功",2000);

    }

}

void MainWindow::loadSettings()//为什么在下面实现函数的时候 函数名不会自动跳出呢 因为private？不对啊 公有继承了 这个文件里还要调用呢
{
    QSettings settings("MyCompany","notpad");
    QSize size = settings.value("windowSize",QSize(600,400)).toSize();
    resize(size);
    QPoint pos = settings.value("windowPos",QPoint(100,100)).toPoint();
    move(pos);
}

void MainWindow::saveSettings(){
    QSettings settings("mycompany","notpad");
    settings.setValue("windowsize",size());
    settings.setValue("windowpos",pos());
}

void MainWindow::loadContent(){
    QString autosavepath = QDir::homePath() + "/便签-自动保存.txt";
    QFile file(autosavepath);
    if(file.exists() && file.open(QIODevice::ReadOnly | QIODevice::Text)){
        QTextStream in(&file);
        QString content = in.readAll();
        if(!content.isEmpty()){
            m_textEdit->setPlainText(content);
            m_currentFilePath = autosavepath;
            setWindowTitle(QString("便签 - %1（自动保存）").arg(QFileInfo(autosavepath).fileName()));
            statusBar()->showMessage("已恢复上次内容",3000);
        }
        file.close();
    }

}

void MainWindow::saveContent(){
    if(!m_textEdit->document()->isEmpty()){
        QString autosavepath = QDir::homePath() + "/便签-自动保存.txt";
        QFile file(autosavepath);
        if(file.open(QIODevice::WriteOnly | QIODevice::Text)){
            QTextStream out(&file);
            out<<m_textEdit->toPlainText();
            file.close();
        }
    }
}


void MainWindow::closeEvent(QCloseEvent *event)
{
    saveContent();
    saveSettings();
    event->accept();
}






















