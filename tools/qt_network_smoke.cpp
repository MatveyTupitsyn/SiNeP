#include <QCoreApplication>
#include <QDebug>
#include <QTcpSocket>

int main(int argc, char* argv[])
{
  QCoreApplication app(argc, argv);

  QTcpSocket socket;

  qInfo() << "Qt headers version:" << QT_VERSION_STR;
  qInfo() << "Qt runtime version:" << qVersion();

  qInfo() << "QTcpSocket successfully created!";
  qInfo() << "Socket state:" << socket.state();

  return 0;
}