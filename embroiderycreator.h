#pragma once

#include <KIO/ThumbnailCreator>

class EmbroideryCreator : public KIO::ThumbnailCreator
{
    Q_OBJECT

public:
    explicit EmbroideryCreator(QObject *parent, const QVariantList &args);
    KIO::ThumbnailResult create(const KIO::ThumbnailRequest &request) override;
};
