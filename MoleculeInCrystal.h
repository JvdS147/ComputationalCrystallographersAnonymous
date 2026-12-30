#ifndef MOLECULEINCRYSTAL_H
#define MOLECULEINCRYSTAL_H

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

#include "Atom.h"

#include <vector>

/*
    A molecule in a crystal, in other words, the atoms have 3D coordinates and these 3D coordinates are fractional coordinates.
    It has a method "is_on_special_position()", which is also pretty specific to a molecule in a crystal.
    The crystal lattice is not stored with the molecule but must be kept track of by the user.

    I guess this means that this molecule can be disordered (whereas a Molecule2D or a Molecule3D cannot be disordered.
    A Molecule2D would be a chemical diagram, just a topology/connectivity, a Molecule3D would be the
    class that you would use in a conformer search, coordinates would be Cartesian and the molecule cannot be disordered.)

    I could imagine that we use the centre of mass to represent the entire molecule (e.g. to check if two molecules are related by symmetry).
    The c.o.m. should then be precalculated and stored.

    Objects of this class can only be created by CrystalStructure::perceive_molecules().

    The object stores indices to atoms in a CrystalStructure.
*/
class MoleculeInCrystal
{
public:

    // @@ Should only be called by CrystalStructure::determine_connectivities(). Currently not enforced.
    explicit MoleculeInCrystal( const std::vector< size_t > & atom_indices );

    size_t natoms() const { return atom_indices_.size(); }

    size_t atom_index( const size_t i ) const { return atom_indices_[i]; }

private:

    std::vector< size_t > atom_indices_;
};

#endif // MOLECULEINCRYSTAL_H

