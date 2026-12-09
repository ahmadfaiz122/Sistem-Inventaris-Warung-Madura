#include "jendelautama.h"

#include <QApplication>

using namespace std;

int main(int argc, char *argv[])
{
    QApplication aplikasi(argc, argv);
    aplikasi.setApplicationName(QStringLiteral("Sistem Inventaris Warung Madura"));
    aplikasi.setOrganizationName(QStringLiteral("Warung Madura"));

    JendelaUtama jendela;
    jendela.show();
    return aplikasi.exec();
}
