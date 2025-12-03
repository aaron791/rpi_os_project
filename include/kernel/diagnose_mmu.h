#ifndef DIAGNOSE_MMU_H
#define DIAGNOSE_MMU_H

/*
* \brief Checks if the mmu is setup correctly
* \param l1_table Pointer to the  L1 table
*/
void check_mmu_1_to_1(void* l1_table);

#endif // DIAGNOSE_MMU_H
