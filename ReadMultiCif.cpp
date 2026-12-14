/* *********************************************
Copyright (c) 2013-2026, Cornelis Jan (Jacco) van de Streek
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:
    * Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.
    * Redistributions in binary form must reproduce the above copyright
      notice, this list of conditions and the following disclaimer in the
      documentation and/or other materials provided with the distribution.
    * Neither the name of my employers nor the
      names of its contributors may be used to endorse or promote products
      derived from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL CORNELIS JAN VAN DE STREEK BE LIABLE FOR ANY
DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
********************************************* */

#include "ReadMultiCif.h"
#include "CrystalStructure.h"
#include "FileName.h"
#include "ReadCif.h"
#include "StringFunctions.h"
#include "TextFileReader.h"

#include <stdexcept>

// ********************************************************************************

void read_multi_cif( const FileName & file_name, std::vector< CrystalStructure > & crystal_structures )
{
    crystal_structures.clear();
    TextFileReader text_file_reader_1( file_name );
    text_file_reader_1.set_skip_empty_lines( true );
    std::string line;
    bool more_left = text_file_reader_1.get_next_line( line );
    text_file_reader_1.push_back_last_line();
    while ( more_left && text_file_reader_1.get_next_line( line ) )
    {
        size_t iPos = to_lower( line ).find( "data_" );
        if ( iPos == std::string::npos )
        {
            std::cout << line << std::endl;
            throw std::runtime_error( "First line does not contain data_ keyword." );
        }
        std::vector< std::string > lines;
        lines.push_back( line ); // The line containing "data_".
        more_left = text_file_reader_1.get_next_line( line );
        while ( more_left && ( to_lower( line ).find( "data_" ) == std::string::npos ) )
        {
            lines.push_back( line );
            more_left = text_file_reader_1.get_next_line( line );
        }
        text_file_reader_1.push_back_last_line();
        TextFileReader tfr( lines );
        CrystalStructure crystal_structure;
        read_cif( tfr, crystal_structure );
        crystal_structures.push_back( crystal_structure );
    }
}

// ********************************************************************************

