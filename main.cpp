#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
  QApplication a(argc, argv);

  // 关键：不默认加载任何翻译，使用原始英文文本
  MainWindow w;
  w.show();

  return a.exec();
}
