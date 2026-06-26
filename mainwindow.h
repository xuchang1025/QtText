#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QCloseEvent>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QSettings>
#include <QTimer>
#include <QApplication>
#include <QFileInfo>

#include <QSqlDatabase>//数据库连结
#include <QSqlQuery>   //执行sql语句
#include <QSqlError>   //捕获数据库错误

//基于上次notepad的代码 进行数据库功能迭代

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onNewFile();       // 新建文件
    void onOpenFile();      // 打开文件
    void onSaveFile();      // 保存文件
    void onAutoSave();      // 自动保存

private:
    void initDatabase();    //初始化数据库
    void loadContentFromDB();//从数据库读取 内容
    void saveContentToDB(); //向数据库保存内容

    void loadSettings();    // 加载设置
    void saveSettings();    // 保存设置


    QSqlDatabase m_db;
    QTextEdit *m_textEdit;
    QString m_currentFilePath;  // 当前文件路径
};

#endif
