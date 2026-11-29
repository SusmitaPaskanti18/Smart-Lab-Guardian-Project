//DEFINES.h

// Define WRITEBYTE as a named constant or reusable macro for this module.
#define WRITEBYTE(WORD,STARTBIT,BYTE) \
        WORD=((WORD&~(0xFFU <<STARTBIT))| \
				      (((unsigned int)BYTE & 0xFFU )<<STARTBIT))

// Define READBIT as a named constant or reusable macro for this module.
#define READBIT(WORD,BIT) ((WORD>>BIT)&1)

// Define WRITENIBBLE as a named constant or reusable macro for this module.
#define WRITENIBBLE(WORD,STARTBIT,NIBBLE) \
        WORD = ((WORD & ~(0x0F << STARTBIT)) | \
                (NIBBLE << STARTBIT)) 
				
				
// Define READNIBBLE as a named constant or reusable macro for this module.
#define READNIBBLE(WORD,NIBBLE) \
        ((WORD >> NIBBLE) & 0x0F)
          
							
// Define LAB_START_HOUR as a named constant or reusable macro for this module.
#define LAB_START_HOUR     9
// Define LAB_END_HOUR as a named constant or reusable macro for this module.
#define LAB_END_HOUR       20
							
