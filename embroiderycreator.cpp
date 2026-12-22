#include "embroiderycreator.h"

#include <KPluginFactory>
#include <QDir>
#include <QFileInfo>
#include <QImage>
#include <QProcess>
#include <QStandardPaths>
#include <QTemporaryFile>

K_PLUGIN_CLASS_WITH_JSON(EmbroideryCreator, "embroiderythumbnailer.json")

EmbroideryCreator::EmbroideryCreator(QObject *parent, const QVariantList &args)
    : KIO::ThumbnailCreator(parent, args)
{
}

KIO::ThumbnailResult EmbroideryCreator::create(const KIO::ThumbnailRequest &request)
{
    const QString inputPath = request.url().toLocalFile();
    if (inputPath.isEmpty()) {
        return KIO::ThumbnailResult::fail();
    }

    QString helper = QStandardPaths::findExecutable(QStringLiteral("embroidery-thumb"));
    if (helper.isEmpty()) {
        const QString fallback = QDir::homePath() + QStringLiteral("/.local/bin/embroidery-thumb");
        if (QFileInfo::exists(fallback)) {
            helper = fallback;
        }
    }
    if (helper.isEmpty()) {
        return KIO::ThumbnailResult::fail();
    }

    QTemporaryFile outFile(QDir::tempPath() + QStringLiteral("/embroidery-thumb-XXXXXX.png"));
    outFile.setAutoRemove(false);
    if (!outFile.open()) {
        return KIO::ThumbnailResult::fail();
    }
    const QString outputPath = outFile.fileName();
    outFile.close();

    const int size = qMax(64, qMax(request.targetSize().width(), request.targetSize().height()));
    QProcess proc;
    proc.start(helper, {QString::number(size), inputPath, outputPath});
    if (!proc.waitForFinished(15000) || proc.exitStatus() != QProcess::NormalExit || proc.exitCode() != 0) {
        QFile::remove(outputPath);
        return KIO::ThumbnailResult::fail();
    }

    QImage image;
    const bool loaded = image.load(outputPath, "PNG");
    QFile::remove(outputPath);

    if (!loaded || image.isNull()) {
        return KIO::ThumbnailResult::fail();
    }

    return KIO::ThumbnailResult::pass(image);
}

#include "embroiderycreator.moc"
