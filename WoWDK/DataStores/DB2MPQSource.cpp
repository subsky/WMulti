/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "DB2MPQSource.h"
#include <boost/filesystem/operations.hpp>

DB2MPQSource::DB2MPQSource(CMPQ* pmpq, tstring const& fileName)
{
    _mpq = pmpq;
    _file = _mpq->OpenFile(fileName.c_str());
}

DB2MPQSource::~DB2MPQSource()
{
    if (_file)
        _mpq->Close(_file);
}

bool DB2MPQSource::IsOpen() const
{
    return _file != nullptr;
}

bool DB2MPQSource::Read(void* buffer, std::size_t numBytes)
{
    return _mpq->ReadFile(_file, (unsigned char*)buffer, numBytes) == numBytes;
}

int64 DB2MPQSource::GetPosition() const
{
    return _mpq->GetPointer(_file);
}

bool DB2MPQSource::SetPosition(int64 position)
{
    return _mpq->Seek(_file, (uint32)position, (position >> 32), FILE_BEGIN) == (uint32)position;
}

int64 DB2MPQSource::GetFileSize() const
{
    return _mpq->GetFileSize(_file);
}

char const* DB2MPQSource::GetFileName() const
{
    return NULL;
}

DB2EncryptedSectionHandling DB2MPQSource::HandleEncryptedSection(DB2SectionHeader const& /*sectionHeader*/) const
{
    return DB2EncryptedSectionHandling::Skip;
}
