/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2010 MaNGOS <http://getmangos.com/>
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

#include "VMapDefinitions.h"
#include "VMapFactory.h"
#include "VMapManager2.h"

namespace VMAP
{
	VMapFactory VMapFactory::instance;
    //===============================================
    // just return the instance
    IVMapManager* VMapFactory::createOrGetVMapManager(ILog &log)
    {
		if (!m_vmgr)
        	m_vmgr = new VMapManager2(log);                // should be taken from config ... Please change if you like :-)
		return m_vmgr;
    }

    //===============================================
    // delete all internal data structures
    void VMapFactory::clear(IVMapManager *vmgr)
    {
		if (vmgr)
			delete vmgr;
	}
}
