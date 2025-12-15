#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QComboBox>
#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QTranslator>
#include <QVBoxLayout>

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private slots:
  void onLanguageChanged(int index);
  void onGreetButtonClicked();

private:
  // 新增：刷新UI文本的函数
  void refreshUI();

  QWidget *centralWidget;
  QVBoxLayout *mainLayout;
  QLabel *titleLabel;
  QComboBox *languageCombo;
  QPushButton *greetButton;
  QLabel *messageLabel;
  QLabel *selectLanguageLabel; // 新增：保存“Select Language:”标签指针
  QTranslator *translator;
};

#endif // MAINWINDOW_H
