# 1.介绍

翻译家：QT进行多语言的模块叫翻译家，实现上就是使用QTranslator *translator;加载不同的语言文件就可以实现中英文切换

# 2.使用步骤

## 2.1.代码中使用tr将所有字符串包裹起来

greetButton = new QPushButton(tr("Greet"), this);

## 2.2.创建对应的语言文件.ts

CMakeList中添加set(TS_FILES translations/demo_zh_CN.ts)

## 2.3.使用翻译家进行翻译

QT的程序linguist

## 2.4.将翻译好的.ts文件编译成.qm文件

CMakeList中添加qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})

## 2.5.切换翻译文件.qm

运行的时候可以通过某个控件响应消息，让QTranslator *translator.loda(en.qm/ch.qm)加载不同的.qm文件

# 3.构建

## 3.1进入构建目录

cd build

## 3.2重新生成.ts文件
make translations

## 3.3编辑中文翻译（确保完成翻译并标记为已完成）
linguist ../translations/demo_zh_CN.ts

## 3.4重新编译
make

## 3.5运行程序（从build目录中）
./qt_translation_demo