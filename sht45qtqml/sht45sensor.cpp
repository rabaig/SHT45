#include "sht45sensor.h"
#include <QDebug>

Q_LOGGING_CATEGORY(sensorLog, "sht45.sensor")

SHT45Sensor::SHT45Sensor(QObject *parent)
    : QObject(parent)
    , m_port(new QSerialPort(this))
    , m_reconnectTimer(new QTimer(this))
{
    m_reconnectTimer->setInterval(2000);
    connect(m_reconnectTimer, &QTimer::timeout, this, &SHT45Sensor::tryConnect);

    connect(m_port, &QSerialPort::readyRead,
            this,   &SHT45Sensor::onReadyRead);
    connect(m_port, &QSerialPort::errorOccurred,
            this,   &SHT45Sensor::onErrorOccurred);

    tryConnect();
}

void SHT45Sensor::tryConnect()
{
    if (m_port->isOpen()) {
        m_reconnectTimer->stop();
        return;
    }

    const QString portName = detectPort();
    if (portName.isEmpty()) {
        qCDebug(sensorLog) << "No port found, retrying in 2s...";
        m_reconnectTimer->start();
        return;
    }

    qCInfo(sensorLog) << "Attempting connection on" << portName;

    m_port->setPortName(portName);
    m_port->setBaudRate(QSerialPort::Baud115200);
    m_port->setDataBits(QSerialPort::Data8);
    m_port->setParity(QSerialPort::NoParity);
    m_port->setStopBits(QSerialPort::OneStop);
    m_port->setFlowControl(QSerialPort::NoFlowControl);

    if (m_port->open(QIODevice::ReadOnly)) {
        qCInfo(sensorLog) << "Connected to" << portName;
        m_buffer.clear();
        m_reconnectTimer->stop();
        setConnected(true);
    } else {
        qCWarning(sensorLog) << "Failed to open" << portName << ":" << m_port->errorString();
        m_reconnectTimer->start();
    }
}

QString SHT45Sensor::detectPort() const
{
    const auto ports = QSerialPortInfo::availablePorts();
    qCInfo(sensorLog) << "Scanning" << ports.size() << "serial port(s)...";

    for (const QSerialPortInfo &info : ports) {
        qCDebug(sensorLog) << "  Port:" << info.portName()
                           << "| Description:" << info.description()
                           << "| Manufacturer:" << info.manufacturer()
                           << "| VID:" << Qt::hex << info.vendorIdentifier()
                           << "| PID:" << info.productIdentifier();

        // Match common USB-serial devices (ttyACM* or ttyUSB*)
        if (info.portName().startsWith("ttyACM") || info.portName().startsWith("ttyUSB")) {
            qCInfo(sensorLog) << "Auto-detected port:" << info.portName();
            return info.portName();
        }
    }

    return {};
}

void SHT45Sensor::onReadyRead()
{
    m_buffer += m_port->readAll();

    while (m_buffer.contains('\n')) {
        int idx = m_buffer.indexOf('\n');
        QString line = QString::fromUtf8(m_buffer.left(idx)).trimmed();
        m_buffer = m_buffer.mid(idx + 1);
        parseLine(line);
    }
}

void SHT45Sensor::parseLine(const QString &line)
{
    if (line.isEmpty() || line.startsWith('#'))
        return;

    const QStringList parts = line.split(',');
    if (parts.size() < 4)
        return;

    bool ok;

    const QString sn = parts[0].trimmed();
    if (sn != m_serialNumber) {
        m_serialNumber = sn;
        emit serialNumberChanged();
    }

    const double temp = parts[1].trimmed().toDouble(&ok);
    if (ok && temp != m_temperature) {
        m_temperature = temp;
        emit temperatureChanged();
    }

    const double hum = parts[2].trimmed().toDouble(&ok);
    if (ok && hum != m_humidity) {
        m_humidity = hum;
        emit humidityChanged();
    }

    const int touch = parts[3].trimmed().toInt(&ok);
    if (ok && touch != m_touch) {
        m_touch = touch;
        emit touchChanged();
    }
}

void SHT45Sensor::onErrorOccurred(QSerialPort::SerialPortError error)
{
    if (error == QSerialPort::NoError)
        return;

    qCWarning(sensorLog) << "Serial port error:" << m_port->errorString();
    m_port->close();
    setConnected(false);
    qCInfo(sensorLog) << "Disconnected, will attempt reconnect...";
    m_reconnectTimer->start();
}

void SHT45Sensor::setConnected(bool connected)
{
    if (connected != m_connected) {
        m_connected = connected;
        emit connectedChanged();
    }
}
