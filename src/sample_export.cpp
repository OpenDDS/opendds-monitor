#include "sample_export.h"

#include <QDir>
#include <QFile>
#include <QHash>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStringList>
#include <QTextStream>

#include <functional>


namespace {

//------------------------------------------------------------------------------
bool writeFile(const QString& path, const std::function<void(QTextStream&)>& write, QString& error)
{
    // The target is only replaced if everything could be written
    QSaveFile file(path);
    QString reason;
    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&file);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        out.setCodec("UTF-8");
#endif
        write(out);
        out.flush();
        // A short write, such as with a full disk, might only be reported by the stream
        if (out.status() != QTextStream::Ok && file.error() == QFileDevice::NoError)
        {
            reason = "The disk may be full";
        }
        else if (out.status() == QTextStream::Ok && file.commit())
        {
            return true;
        }
    }

    error = QString("Could not write \"%1\": %2").arg(path, reason.isEmpty() ? file.errorString() : reason);
    return false;
}


//------------------------------------------------------------------------------
/// Bytes displayed as ASCII can be control characters, including null
QString escapeControl(const QString& value)
{
    QString result;
    for (const QChar c : value)
    {
        const ushort code = c.unicode();
        if ((code < 0x20 && c != '\t' && c != '\n' && c != '\r') || code == 0x7f)
        {
            result += QString("\\x%1").arg(code, 2, 16, QChar('0'));
        }
        else
        {
            result += c;
        }
    }
    return result;
}


//------------------------------------------------------------------------------
QString csvField(QString value)
{
    static const QRegularExpression special("[\",\r\n]");
    if (value.contains(special))
    {
        value.replace("\"", "\"\"");
        value = "\"" + value + "\"";
    }
    return value;
}


//------------------------------------------------------------------------------
void writeText(QTextStream& out, const ExportSample& sample)
{
    out << "Sample: " << sample.name << "\n";
    for (const auto& member : sample.members)
    {
        QString value = escapeControl(member.second);
        value.replace("\n", "\\n").replace("\r", "\\r");
        out << member.first << ": " << value << "\n";
    }
}

}


//------------------------------------------------------------------------------
bool exportSamplesToCsv(const QString& path, const QList<ExportSample>& samples, QString& error)
{
    // Samples can have different members, such as with sequences and unions
    QStringList header("Sample");
    QHash<QString, int> columns;
    for (const ExportSample& sample : samples)
    {
        for (const auto& member : sample.members)
        {
            if (!columns.contains(member.first))
            {
                columns.insert(member.first, static_cast<int>(header.size()));
                header << member.first;
            }
        }
    }

    return writeFile(path, [&](QTextStream& out)
    {
        const auto writeRow = [&out](QStringList row)
        {
            for (QString& field : row)
            {
                field = csvField(field);
            }
            out << row.join(",") << "\n";
        };

        writeRow(header);
        for (const ExportSample& sample : samples)
        {
            QStringList row(sample.name);
            while (row.size() < header.size())
            {
                row << QString();
            }
            for (const auto& member : sample.members)
            {
                row[columns.value(member.first)] = escapeControl(member.second);
            }
            writeRow(row);
        }
    }, error);
}


//------------------------------------------------------------------------------
bool exportSamplesToText(const QString& path, const QList<ExportSample>& samples, QString& error)
{
    return writeFile(path, [&](QTextStream& out)
    {
        for (const ExportSample& sample : samples)
        {
            writeText(out, sample);
            out << "\n";
        }
    }, error);
}


//------------------------------------------------------------------------------
bool exportSamplesToFolder(const QString& folder, const QString& prefix,
                           const QList<ExportSample>& samples, QString& error)
{
    const QDir dir(folder);
    for (const ExportSample& sample : samples)
    {
        // More than one sample can have the same timestamp
        const QString base = dir.filePath(toFileName(prefix + "_" + sample.name));
        QString path = base + ".txt";
        for (int i = 2; QFile::exists(path); ++i)
        {
            path = base + "_" + QString::number(i) + ".txt";
        }

        if (!writeFile(path, [&](QTextStream& out) { writeText(out, sample); }, error))
        {
            return false;
        }
    }
    return true;
}


//------------------------------------------------------------------------------
QString toFileName(const QString& name)
{
    static const QRegularExpression invalid("[\\\\/:*?\"<>|\\x00-\\x1f]");
    return QString(name).replace(invalid, "-");
}


/**
 * @}
 */
