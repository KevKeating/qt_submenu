#include <QApplication>
#include <QLabel>
#include <QMenu>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWidget>

#ifdef __EMSCRIPTEN__
#include <emscripten/bind.h>
#endif

class MyApp : public QWidget {
    Q_OBJECT

public:
    MyApp(QWidget *parent = nullptr) : QWidget(parent) {
        auto *layout = new QVBoxLayout(this);

        auto *toolButton = new QToolButton(this);
        toolButton->setText("Menu");
        toolButton->setPopupMode(QToolButton::InstantPopup);

        auto *menu = new QMenu(this);
        menu->addAction("menu entry", this, [this]() {
            m_label->setText("menu entry clicked");
        });

        auto *submenu = menu->addMenu("submenu");
        submenu->addAction("submenu entry", this, [this]() {
            m_label->setText("submenu entry clicked");
        });

        toolButton->setMenu(menu);
        layout->addWidget(toolButton);

        m_label = new QLabel("nothing clicked yet", this);
        layout->addWidget(m_label);
    }

private:
    QLabel *m_label;
};

MyApp &get_app_instance() {
    static MyApp instance;
    return instance;
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MyApp &myApp = get_app_instance();
    myApp.show();
    return app.exec();
}

#include "main.moc"
