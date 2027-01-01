// HYPOTHESIS: the texts that the result screens print form a data-only unit behind if_simple_result_task.cpp (the vtables
// and the inline strings of that unit come before them, as with mu_menu_strings.cpp). The file name is a guess.
// BYTES: preserve the UTF-8 strings across the compiler's source encoding conversion.

// Each text in English and Japanese (ifVsResultTask reads the English one).
struct ifVsResultTeamName {
    const char* m_name;
    const char* m_nameJp;
};
ifVsResultTeamName lbl_8059E348 = {"NO CONTEST", "\xE3\x83\x8E\xE3\x83\xBC\xE3\x82\xB3\xE3\x83\xB3\xE3\x83\x86\xE3\x82\xB9\xE3\x83\x88"}; // "no contest"
ifVsResultTeamName lbl_8045B650[] = {
    {"RED TEAM", "\xE3\x83\xAC\xE3\x83\x83\xE3\x83\x89\xE3\x83\x81\xE3\x83\xBC\xE3\x83\xA0"}, // "red team"
    {"BLUE TEAM", "\xE3\x83\x96\xE3\x83\xAB\xE3\x83\xBC\xE3\x83\x81\xE3\x83\xBC\xE3\x83\xA0"}, // "blue team"
    {"GREEN TEAM", "\xE3\x82\xB0\xE3\x83\xAA\xE3\x83\xBC\xE3\x83\xB3\xE3\x83\x81\xE3\x83\xBC\xE3\x83\xA0"}, // "green team"
};

// The full width characters that the numbers are printed from.
const char* lbl_8045B674[] = {
    "\xEF\xBC\x90", // 0
    "\xEF\xBC\x91", // 1
    "\xEF\xBC\x92", // 2
    "\xEF\xBC\x93", // 3
    "\xEF\xBC\x94", // 4
    "\xEF\xBC\x95", // 5
    "\xEF\xBC\x96", // 6
    "\xEF\xBC\x97", // 7
    "\xEF\xBC\x98", // 8
    "\xEF\xBC\x99", // 9
    "\xEF\xBC\x8B", // plus
    "\xEF\xBC\x8D", // minus
    "\xE2\x88\x9E", // infinity
    "\xEF\xBC\xB0", // P
    "\xEF\xBC\xA3\xEF\xBC\xB0\xEF\xBC\xB5", // CPU
    "\xEF\xBC\xA3\xEF\xBC\xB0", // CP
    "\xC3\x97", // multiplication sign
    "\xEF\xBC\x9A", // colon
    "\xE3\x80\x80", // blank
};
