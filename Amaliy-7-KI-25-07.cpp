// =============================================================
// GUI_KI_25_07 — Uyga vazifa 7: Matn va rang sozlagichi
// KI_25_07 — MAMADALIYEV JAVLONBEK
// Alohida (mustaqil) dastur. Qt Widgets.
// =============================================================

#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <QFileDialog>
#include <QColorDialog>
#include <QFontDialog>
#include <QFile>
#include <QTextCursor>
#include <QTextCharFormat>
#include <QColor>
#include <QFont>
#include <QMessageBox>

static QWidget *task7()
{
    QWidget *w = new QWidget;
    auto *open = new QPushButton("Fayl ochish");
    auto *color = new QPushButton("Rang");
    auto *font = new QPushButton("Shrift");
    auto *save = new QPushButton("Saqlash");
    auto *editor = new QTextEdit;
    auto *path = new QLabel("Fayl: —");
    auto *btns = new QHBoxLayout;
    btns->addWidget(open); btns->addWidget(color);
    btns->addWidget(font); btns->addWidget(save);
    auto *root = new QVBoxLayout(w);
    root->addLayout(btns); root->addWidget(editor); root->addWidget(path);

    QObject::connect(open, &QPushButton::clicked, [=]() {
        QString p = QFileDialog::getOpenFileName(w, "Matn faylini ochish", QString(),
                                                 "Matn fayllari (*.txt);;Barcha fayllar (*)");
        if (p.isEmpty()) return;                       // Bekor qilish
        QFile f(p);
        if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QMessageBox::critical(w, "Xato", "Fayl ochilmadi."); return;
        }
        editor->setPlainText(QString::fromUtf8(f.readAll()));
        path->setText("Fayl: " + p);
    });
    QObject::connect(color, &QPushButton::clicked, [=]() {
        QColor c = QColorDialog::getColor(editor->textColor(), w, "Matn rangi",
                                          QColorDialog::ShowAlphaChannel);
        if (!c.isValid()) return;                      // Bekor qilish
        QTextCursor cur = editor->textCursor();
        if (!cur.hasSelection()) cur.select(QTextCursor::Document);
        QTextCharFormat fmt; fmt.setForeground(c); cur.mergeCharFormat(fmt);
    });
    QObject::connect(font, &QPushButton::clicked, [=]() {
        bool ok = false;
        QFont f = QFontDialog::getFont(&ok, editor->font(), w, "Shrift tanlash");
        if (!ok) return;                               // Bekor qilish
        QTextCursor cur = editor->textCursor();
        if (!cur.hasSelection()) cur.select(QTextCursor::Document);
        QTextCharFormat fmt; fmt.setFont(f); cur.mergeCharFormat(fmt);
    });
    QObject::connect(save, &QPushButton::clicked, [=]() {
        if (QMessageBox::question(w, "Tasdiqlash", "Faylni saqlaysizmi?",
                                  QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes)
            return;
        QString p = QFileDialog::getSaveFileName(w, "Saqlash", QString(),
                                                 "Matn fayllari (*.txt)");
        if (p.isEmpty()) return;
        QFile f(p);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::critical(w, "Xato", "Fayl yozilmadi."); return;
        }
        f.write(editor->toPlainText().toUtf8());
        QMessageBox::information(w, "Tayyor", "Fayl saqlandi.");
    });
    return w;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget *w = task7();
    w->setWindowTitle("7-vazifa — Matn va rang sozlagichi");
    w->resize(720, 560);
    w->show();
    return app.exec();
}
