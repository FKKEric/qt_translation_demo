#include "mainwindow.h"
#include <QApplication>
#include <QFile>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), translator(nullptr) {
  // 初始文本使用英文（tr()包裹的原始字符串）
  setWindowTitle(tr("Translation Demo"));
  setMinimumSize(400, 300);

  centralWidget = new QWidget(this);
  mainLayout = new QVBoxLayout(centralWidget);
  setCentralWidget(centralWidget);

  titleLabel = new QLabel(tr("Qt Translation Example"), this);
  QFont font = titleLabel->font();
  font.setPointSize(14);
  titleLabel->setFont(font);
  mainLayout->addWidget(titleLabel);

  selectLanguageLabel = new QLabel(tr("Select Language:"), this);
  mainLayout->addWidget(selectLanguageLabel);
  languageCombo = new QComboBox(this);
  languageCombo->addItem("English", "en");
  languageCombo->addItem("中文", "zh_CN");
  // 默认选中英文
  languageCombo->setCurrentIndex(0);
  mainLayout->addWidget(languageCombo);

  greetButton = new QPushButton(tr("Greet"), this);
  mainLayout->addWidget(greetButton);

  messageLabel = new QLabel(tr("Welcome to the translation demo"), this);
  mainLayout->addWidget(messageLabel);

  connect(languageCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
          this, &MainWindow::onLanguageChanged);
  connect(greetButton, &QPushButton::clicked, this,
          &MainWindow::onGreetButtonClicked);
}

MainWindow::~MainWindow() {
  if (translator) {
    qApp->removeTranslator(translator);
    delete translator;
  }
}

void MainWindow::onLanguageChanged(int index) {
  if (index < 0 || index >= languageCombo->count())
    return;

  QString lang = languageCombo->itemData(index).toString();
  QApplication *app = qApp;

  // 无论切换到哪种语言，先清理现有翻译器
  if (translator) {
    app->removeTranslator(translator);
    delete translator;
    translator = nullptr;
  }

  // 中文：加载翻译文件
  if (lang == "zh_CN") {
    translator = new QTranslator(this);
    QString qmFile = QString("translations/demo_%1.qm").arg(lang);

    if (!QFile::exists(qmFile)) {
      QMessageBox::warning(this, tr("File Not Found"),
                           tr("Translation file not found: %1").arg(qmFile));
      return;
    }

    if (!translator->load(qmFile)) {
      QMessageBox::warning(this, tr("Load Failed"),
                           tr("Failed to load translation: %1").arg(qmFile));
      delete translator;
      translator = nullptr;
      return;
    }

    app->installTranslator(translator);
  }
  // 英文：不加载任何翻译器（使用原始tr()字符串）

  // 强制刷新所有界面文本
  refreshUI();
}

// 新增：单独的UI刷新函数，确保所有文本都被重新翻译
void MainWindow::refreshUI() {
  setWindowTitle(tr("Translation Demo"));
  titleLabel->setText(tr("Qt Translation Example"));
  if (selectLanguageLabel) {
    selectLanguageLabel->setText(tr("Select Language:"));
  }
  greetButton->setText(tr("Greet"));
  messageLabel->setText(tr("Welcome to the translation demo"));
}

void MainWindow::onGreetButtonClicked() {
  QMessageBox::information(this, tr("Greeting"), tr("Hello, World!"));
}
