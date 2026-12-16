#include "PasswordHasher.h"

#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

#include <QByteArray>
#include <QStringList>

namespace
{
    constexpr int ITERATIONS = 210000;
    constexpr int SALT_LENGTH = 16;
    constexpr int HASH_LENGTH = 32;
}

QString PasswordHasher::hashPassword(const QString &password)
{
    QByteArray salt(SALT_LENGTH, 0);
    if (RAND_bytes(reinterpret_cast<unsigned char *>(salt.data()), SALT_LENGTH) != 1)
    {
        return QString();
    }

    QByteArray passwordBytes = password.toUtf8();
    QByteArray derived(HASH_LENGTH, 0);
    const int result = PKCS5_PBKDF2_HMAC(
        passwordBytes.constData(),
        passwordBytes.size(),
        reinterpret_cast<const unsigned char *>(salt.constData()),
        salt.size(),
        ITERATIONS,
        EVP_sha256(),
        HASH_LENGTH,
        reinterpret_cast<unsigned char *>(derived.data()));
    if (result != 1)
    {
        return QString();
    }

    return QStringLiteral("pbkdf2_sha256$%1$%2$%3")
        .arg(ITERATIONS)
        .arg(QString::fromLatin1(salt.toBase64()))
        .arg(QString::fromLatin1(derived.toBase64()));
}

bool PasswordHasher::verifyPassword(const QString &password,
                                    const QString &encodedHash)
{
    const QStringList parts = encodedHash.split('$');
    if (parts.size() != 4 || parts[0] != QStringLiteral("pbkdf2_sha256"))
    {
        return false;
    }
    bool ok = false;
    const int iterations = parts[1].toInt(&ok);
    if (!ok || iterations <= 0 || iterations > 1000000)
    {
        return false;
    }

    const QByteArray salt = QByteArray::fromBase64(parts[2].toLatin1());
    const QByteArray expected = QByteArray::fromBase64(parts[3].toLatin1());
    if (salt.isEmpty() || expected.isEmpty())
    {
        return false;
    }

    QByteArray passwordBytes = password.toUtf8();
    QByteArray derived(expected.size(), 0);
    const int result = PKCS5_PBKDF2_HMAC(
        passwordBytes.constData(),
        passwordBytes.size(),
        reinterpret_cast<const unsigned char *>(salt.constData()),
        salt.size(),
        iterations,
        EVP_sha256(),
        derived.size(),
        reinterpret_cast<unsigned char *>(derived.data()));
    if (result != 1)
    {
        return false;
    }

    return CRYPTO_memcmp(
               derived.constData(),
               expected.constData(),
               static_cast<size_t>(expected.size())) == 0;
}
