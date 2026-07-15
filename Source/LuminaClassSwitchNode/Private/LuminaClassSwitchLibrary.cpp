#include "LuminaClassSwitchLibrary.h"

bool ULuminaClassSwitchLibrary::NotEqual_ClassClass(TSubclassOf<UObject> A, TSubclassOf<UObject> B)
{
	// Exact-class comparison. Return true when they differ so the switch keeps
	// searching; a false result means this case matched.
	//
	// For "match subclasses too" semantics, swap the line below for:
	//     return !(*A && *B && A->IsChildOf(B));
	return *A != *B;
}
