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
    void loadSettings();    // 加载设置
    void saveSettings();    // 保存设置
    void loadContent();     // 加载上次内容
    void saveContent();     // 保存内容到文件

    QTextEdit *m_textEdit;
    QString m_currentFilePath;  // 当前文件路径
};

#endif
