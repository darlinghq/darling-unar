/*
 * Copyright (C) 2026 Lubos Dolezel
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 */

// Stands in for StuffItXEnglishDictionary.c, the dictionary of the StuffIt X "English" method, which
// is not built (it carries no licence statement). XADStuffItXEnglishHandle decodes the table and
// checks its CRC before use; with this all-zero table the check fails and the entries that use the
// English method report an unknown error, while every other StuffIt X method works.
unsigned char StuffItXEnglishDictionary[325602];
