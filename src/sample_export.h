#ifndef DDS_SAMPLE_EXPORT_H
#define DDS_SAMPLE_EXPORT_H

#include <QList>
#include <QPair>
#include <QString>

/**
 * @brief The displayed contents of a sample.
 */
struct ExportSample
{
    /// The sample name (timestamp).
    QString name;

    /// The name and displayed value of each member.
    QList<QPair<QString, QString>> members;
};

/**
 * @brief Write samples to a CSV file with a row per sample and a column per member.
 * @param[in] path The file to write.
 * @param[in] samples The samples to write.
 * @param[out] error The reason for a failure.
 * @return True if successful.
 */
bool exportSamplesToCsv(const QString& path, const QList<ExportSample>& samples, QString& error);

/**
 * @brief Write samples to a single text file.
 * @param[in] path The file to write.
 * @param[in] samples The samples to write.
 * @param[out] error The reason for a failure.
 * @return True if successful.
 */
bool exportSamplesToText(const QString& path, const QList<ExportSample>& samples, QString& error);

/**
 * @brief Write each sample to its own text file. Existing files are not replaced.
 * @param[in] folder The existing folder for the new files.
 * @param[in] prefix The start of each file name.
 * @param[in] samples The samples to write.
 * @param[out] error The reason for a failure.
 * @return True if successful.
 */
bool exportSamplesToFolder(const QString& folder, const QString& prefix,
                           const QList<ExportSample>& samples, QString& error);

/// Replace the characters that aren't allowed in file names on all platforms.
QString toFileName(const QString& name);

#endif

/**
 * @}
 */
