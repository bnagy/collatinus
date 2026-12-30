/*      lookup_main.cpp
 *
 *  This file is part of COLLATINUS.
 *
 *  COLLATINUS is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  COLLATINVS is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with COLLATINUS; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 *
 *  A small command-line client for lexical and prosodic lookups.  It loads
 *  the same lexicon and Scandeur engine as the daemon and writes one JSON
 *  object per input word, so callers do not have to parse the daemon's
 *  human-readable HTML output.
 *
 *  Usage: collatinus-lookup [--data DIR] [--scansions-only] [--stream] [WORD ...]
 *  With no words, one word per line is read from stdin.  With --stream, each
 *  answer is written and flushed as soon as its line arrives, so a caller can
 *  keep one process alive for many lookups.
 */
#include <QCoreApplication>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSet>
#include <QStringList>
#include <QTextStream>

#include <iostream>
#include <string>

#include "ch.h"
#include "lemCore.h"
#include "lemme.h"
#include "scandeur.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QString dataDir;
    QStringList words;
    bool scansionsOnly = false;
    bool stream = false;
    const QStringList args = app.arguments();
    for (int i = 1; i < args.size(); ++i)
    {
        if (args[i] == "--data" && i + 1 < args.size())
        {
            dataDir = args[++i];
            continue;
        }
        if (args[i] == "--scansions-only")
        {
            scansionsOnly = true;
            continue;
        }
        if (args[i] == "--stream")
        {
            stream = true;
            continue;
        }
        words << args[i];
    }
    if (!stream && words.isEmpty())
    {
        QFile input;
        input.open(stdin, QIODevice::ReadOnly);
        QTextStream in(&input);
        in.setCodec("UTF-8");
        while (!in.atEnd())
        {
            const QString line = in.readLine().trimmed();
            if (!line.isEmpty())
                words << line;
        }
    }
    LemCore core(nullptr, dataDir);
    core.setExtension(true);
    Scandeur scanner(nullptr, &core, dataDir);
    auto writeWord = [&](const QString &word) {
        bool found = false;
        QStringList scansions = scanner.lookup(word, &found);
        scansions.removeDuplicates();
        QJsonArray scanArray;
        for (const QString &scansion : scansions)
            scanArray.append(scansion);

        QJsonObject result;
        result["word"] = word;
        result["found"] = found;
        result["scansions"] = scanArray;
        if (!scansionsOnly)
        {
            QJsonArray analysisArray;
            QSet<QString> seen;
            const MapLem analyses = core.lemmatiseM(word, true);
            for (Lemme *lemma : analyses.keys())
            {
                for (const SLem &s : analyses.value(lemma))
                {
                    const QString form = Ch::ajoutSuff(s.grq, s.sufq, lemma->getHyphen(), 0);
                    const QString morpho = core.morpho(s.morpho);
                    const QString key = form + "\t" + lemma->gr() + "\t"
                            + lemma->pos() + "\t" + morpho;
                    if (seen.contains(key))
                        continue;
                    seen.insert(key);
                    QJsonObject analysis;
                    analysis["form"] = form;
                    analysis["lemma"] = lemma->grq();
                    analysis["lemma_key"] = lemma->gr();
                    analysis["pos"] = lemma->pos();
                    analysis["morpho"] = morpho;
                    analysis["tag"] = core.tag(lemma, s.morpho);
                    analysis["frequency"] = lemma->nbOcc();
                    analysisArray.append(analysis);
                }
            }
            result["analyses"] = analysisArray;
        }
        const QByteArray payload = QJsonDocument(result).toJson(QJsonDocument::Compact);
        std::cout.write(payload.constData(), payload.size());
        std::cout.put('\n');
        std::cout.flush();
    };
    if (stream)
    {
        std::string line;
        while (std::getline(std::cin, line))
        {
            const QString word = QString::fromUtf8(line.c_str(), static_cast<int>(line.size())).trimmed();
            if (!word.isEmpty())
                writeWord(word);
        }
    }
    else
    {
        for (const QString &word : words)
            writeWord(word);
    }
    return 0;
}
