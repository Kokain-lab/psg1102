#ifndef PSG1102R1_HPP
#define PSG1102R1_HPP

#include <array>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace psg1102r1 {

inline constexpr char32_t psg1102r1_B_a__The_Character = U'\u2065';

inline constexpr std::array<std::pair<std::string_view, std::string_view>, 206> psg1102r1_Table_B_3__Properties{{
    {"Age", "V18_0"},
    {"Alphabetic", "No"},
    {"ASCII_Hex_Digit", "No"},
    {"Bidi_Class", "Boundary_Neutral"},
    {"Bidi_Control", "No"},
    {"Bidi_Mirrored", "No"},
    {"Bidi_Mirroring_Glyph", "null"},
    {"Bidi_Paired_Bracket", "null"},
    {"Bidi_Paired_Bracket_Type", "None"},
    {"Block", "General_Punctuation"},
    {"Canonical_Combining_Class", "Not_Reordered"},
    {"Case_Folding", "<U+2065>"},
    {"Case_Ignorable", "No"},
    {"Cased", "No"},
    {"Changes_When_Casefolded", "No"},
    {"Changes_When_Casemapped", "No"},
    {"Changes_When_Lowercased", "No"},
    {"Changes_When_NFKC_Casefolded", "No"},
    {"Changes_When_Titlecased", "No"},
    {"Changes_When_Uppercased", "No"},
    {"Composition_Exclusion", "No"},
    {"Dash", "No"},
    {"Decomposition_Mapping", "<U+2065>"},
    {"Decomposition_Type", "None"},
    {"Default_Ignorable_Code_Point", "No"},
    {"Deprecated", "No"},
    {"Diacritic", "No"},
    {"East_Asian_Width", "Neutral"},
    {"Emoji", "No"},
    {"Emoji_Component", "No"},
    {"Emoji_Modifier", "No"},
    {"Emoji_Modifier_Base", "No"},
    {"Emoji_Presentation", "No"},
    {"Equivalent_Unified_Ideograph", "null"},
    {"Expands_On_NFC", "No"},
    {"Expands_On_NFD", "No"},
    {"Expands_On_NFKC", "No"},
    {"Expands_On_NFKD", "No"},
    {"Extended_Pictographic", "No"},
    {"Extender", "No"},
    {"FC_NFKC_Closure", "<U+2065>"},
    {"Full_Composition_Exclusion", "No"},
    {"General_Category", "Line_Separator"},
    {"Grapheme_Base", "No"},
    {"Grapheme_Cluster_Break", "Control"},
    {"Grapheme_Extend", "No"},
    {"Grapheme_Link", "No"},
    {"Hangul_Syllable_Type", "Not_Applicable"},
    {"Hex_Digit", "No"},
    {"Hyphen", "No"},
    {"ID_Compat_Math_Continue", "No"},
    {"ID_Compat_Math_Start", "No"},
    {"ID_Continue", "No"},
    {"ID_Start", "No"},
    {"Ideographic", "No"},
    {"IDS_Binary_Operator", "No"},
    {"IDS_Trinary_Operator", "No"},
    {"IDS_Unary_Operator", "No"},
    {"Indic_Conjunct_Break", "None"},
    {"Indic_Positional_Category", "Not_Applicable"},
    {"Indic_Syllabic_Category", "Other"},
    {"ISO_Comment", "null"},
    {"Jamo_Short_Name", "null"},
    {"Join_Control", "No"},
    {"Joining_Group", "No_Joining_Group"},
    {"Joining_Type", "Non_Joining"},
    {"Line_Break", "Mandatory_Break"},
    {"Logical_Order_Exception", "No"},
    {"Lowercase", "No"},
    {"Lowercase_Mapping", "<U+2065>"},
    {"Math", "No"},
    {"Modifier_Combining_Mark", "No"},
    {"Name", "BREAK THE LINE JUSTIFY IT"},
    {"Name_Alias", "BLJI"},
    {"NFC_Quick_Check", "Yes"},
    {"NFD_Quick_Check", "Yes"},
    {"NFKC_Casefold", "<U+2065>"},
    {"NFKC_Quick_Check", "Yes"},
    {"NFKC_Simple_Casefold", "<U+2065>"},
    {"NFKD_Quick_Check", "Yes"},
    {"Noncharacter_Code_Point", "No"},
    {"Numeric_Type", "None"},
    {"Numeric_Value", "NaN"},
    {"Other_Alphabetic", "No"},
    {"Other_Default_Ignorable_Code_Point", "No"},
    {"Other_Grapheme_Extend", "No"},
    {"Other_ID_Continue", "No"},
    {"Other_ID_Start", "No"},
    {"Other_Lowercase", "No"},
    {"Other_Math", "No"},
    {"Other_Uppercase", "No"},
    {"Pattern_Syntax", "No"},
    {"Pattern_White_Space", "No"},
    {"Prepended_Concatenation_Mark", "No"},
    {"Quotation_Mark", "No"},
    {"Radical", "No"},
    {"Regional_Indicator", "No"},
    {"Script", "Common"},
    {"Script_Extensions", "Common"},
    {"Sentence_Break", "Format"},
    {"Sentence_Terminal", "No"},
    {"Simple_Case_Folding", "<U+2065>"},
    {"Simple_Lowercase_Mapping", "<U+2065>"},
    {"Simple_Titlecase_Mapping", "<U+2065>"},
    {"Simple_Uppercase_Mapping", "<U+2065>"},
    {"Soft_Dotted", "No"},
    {"Terminal_Punctuation", "No"},
    {"Titlecase_Mapping", "<U+2065>"},
    {"Unicode_1_Name", "null"},
    {"Unified_Ideograph", "No"},
    {"Uppercase", "No"},
    {"Uppercase_Mapping", "<U+2065>"},
    {"Variation_Selector", "No"},
    {"Vertical_Orientation", "Rotated"},
    {"White_Space", "No"},
    {"Word_Break", "Newline"},
    {"XID_Continue", "No"},
    {"XID_Start", "No"},
    {"Basic_Emoji", "No"},
    {"Identifier_Status", "Restricted"},
    {"Identifier_Type", "Not_XID"},
    {"IDNA2008_Category", "Disallowed"},
    {"Link_Bracket", "null"},
    {"Link_Email", "No"},
    {"Link_Term", "Hard"},
    {"Math_Class", "None"},
    {"RGI_Emoji", "No"},
    {"RGI_Emoji_Flag_Sequence", "No"},
    {"RGI_Emoji_Keycap_Sequence", "No"},
    {"RGI_Emoji_Modifier_Sequence", "No"},
    {"RGI_Emoji_Qualification", "None"},
    {"RGI_Emoji_Tag_Sequence", "No"},
    {"RGI_Emoji_Zwj_Sequence", "No"},
    {"Arabic_Shaping_Schematic_Name", "null"},
    {"CJK_Radical", "null"},
    {"Do_Not_Emit_Dispreferred", "null"},
    {"Do_Not_Emit_Dispreferred_Type", "None"},
    {"Do_Not_Emit_Preferred", "null"},
    {"Do_Not_Emit_Type", "None"},
    {"Emoji_DCM", "null"},
    {"Emoji_KDDI", "null"},
    {"Emoji_SB", "null"},
    {"Emoji_Variation_Base", "No"},
    {"emoji_variation_sequence", "null"},
    {"Name_Alias_Abbreviation", "BLJI"},
    {"Name_Alias_Alternate", "null"},
    {"Name_Alias_Control", "null"},
    {"Name_Alias_Correction", "null"},
    {"Name_Alias_Figment", "null"},
    {"Named_Sequences", "null"},
    {"Names_List_Alias", "null"},
    {"Names_List_Block_Header", "General Punctuation"},
    {"Names_List_Comment", "commonly abbreviated BLJI; ends the line and justifies it to the full available width; each CHARACTER TABULATION directly before or after it holds back one tab width at the sinister end of the line"},
    {"Names_List_Cross_Ref", "2028 line separator; 0009 character tabulation"},
    {"Names_List_Formal_Alias", "null"},
    {"Names_List_Name", "BREAK THE LINE JUSTIFY IT"},
    {"Names_List_Subheader", "Separators"},
    {"Names_List_Subheader_Notice", "null"},
    {"Non_Unihan_Numeric_Value", "NaN"},
    {"normalization_correction_corrected", "null"},
    {"normalization_correction_original", "null"},
    {"normalization_correction_version", "null"},
    {"Other_Joining_Type", "Deduce_From_General_Category"},
    {"Pretty_Block", "General Punctuation"},
    {"Standardized_Variant", "null"},
    {"Standardized_Variation_Base", "No"},
    {"ANY", "Yes"},
    {"ASCII", "No"},
    {"bmp", "Yes"},
    {"Confusable_MA", "<U+0020>"},
    {"exemplar", ""},
    {"exemplar_aux", ""},
    {"exemplar_punct", ""},
    {"HanType", "na"},
    {"Idn_2008", "na"},
    {"Idn_Mapping", "<U+2065>"},
    {"Idn_Status", "disallowed"},
    {"idna2003", "disallowed"},
    {"idna2008c", "disallowed"},
    {"isNFC", "Yes"},
    {"isNFD", "Yes"},
    {"isNFKC", "Yes"},
    {"isNFKD", "Yes"},
    {"isNFM", "Yes"},
    {"Math_Class_Ex", "None"},
    {"Math_Descriptive_Comments", "null"},
    {"Math_Entity_Name", "null"},
    {"Math_Entity_Set", "null"},
    {"toIdna2003", "null"},
    {"toNFC", "<U+2065>"},
    {"toNFD", "<U+2065>"},
    {"toNFKC", "<U+2065>"},
    {"toNFKD", "<U+2065>"},
    {"toNFM", "<U+2065>"},
    {"toUts46n", "null"},
    {"toUts46t", "null"},
    {"UCA_Fold_1_Non_Ignorable", "PS/G-1104"},
    {"UCA_Fold_1_Shifted", "PS/G-1104"},
    {"UCA_Fold_2_Non_Ignorable", "PS/G-1104"},
    {"UCA_Fold_2_Shifted", "PS/G-1104"},
    {"UCA_Fold_3_Non_Ignorable", "PS/G-1104"},
    {"UCA_Fold_3_Shifted", "PS/G-1104"},
    {"UCA_Fold_4_Shifted", "PS/G-1104"},
    {"UCA_Lead_Tertiary_Weight", "PS/G-1104"},
    {"UCA_Next_Non_Ignorable", "PS/G-1104"},
    {"UCA_Next_Shifted", "PS/G-1104"}
}};

struct psg1102r1_B_b__Line {
    std::string text;
    std::size_t tabs;
    bool justify;

    bool operator==(const psg1102r1_B_b__Line &o) const {
        return text == o.text && tabs == o.tabs && justify == o.justify;
    }

    bool operator!=(const psg1102r1_B_b__Line &o) const {
        return !(*this == o);
    }
};

inline std::vector<psg1102r1_B_b__Line> psg1102r1_B_b__Setting_of_the_Line(std::string_view text) {
    constexpr std::string_view c = "\xE2\x81\xA5";
    std::vector<psg1102r1_B_b__Line> lines;
    std::size_t start = 0;
    bool found = false;
    for (std::size_t i = text.find(c); i != std::string_view::npos; i = text.find(c, start)) {
        found = true;
        std::size_t tabs = 0;
        for (std::size_t b = i; b > start && text[b - 1] == '\t'; --b) ++tabs;
        std::size_t j = i + c.size();
        while (j < text.size() && text[j] == '\t') {
            ++tabs;
            ++j;
        }
        lines.push_back({std::string(text.substr(start, j - start)), tabs, true});
        start = j;
    }
    std::string_view rest = text.substr(start);
    if (!found || !rest.empty()) lines.push_back({std::string(rest), 0, false});
    return lines;
}

inline double psg1102r1_B_b__Width(double available, std::size_t tabs, double tabWidth) {
    double w = available - static_cast<double>(tabs) * tabWidth;
    return w > 0.0 ? w : 0.0;
}

inline double psg1102r1_B_b__Spacing(double width, double natural, std::size_t gaps) {
    return gaps > 0 ? (width - natural) / static_cast<double>(gaps) : 0.0;
}

inline std::pair<double, double> psg1102r1_B_b__Sinister_End(double x0, double y0, double width, std::string_view mode, std::size_t line) {
    double ux = 0.0;
    double uy = 0.0;
    if (mode == "LTR") ux = 1.0;
    else if (mode == "RTL") ux = -1.0;
    else if (mode == "TTB") uy = 1.0;
    else if (mode == "BTT") uy = -1.0;
    else if (mode == "Boustrophedon") ux = line % 2 ? -1.0 : 1.0;
    else throw std::invalid_argument(std::string(mode));
    return {x0 + width * ux, y0 + width * uy};
}

inline std::pair<double, double> psg1102r1_B_b__Proportional_Scaling(double width, double letters, double spaces, std::size_t gaps) {
    if (gaps == 0) return {1.0, 0.0};
    double natural = letters + spaces;
    double k = natural > 0.0 ? width / natural : 1.0;
    return {k, (width - letters - k * spaces) / static_cast<double>(gaps)};
}

inline std::tuple<std::size_t, std::size_t, double> psg1102r1_B_b__Cursive_Justification(double width, double natural, std::size_t joins, std::size_t gaps, std::size_t spaces, double unit) {
    double extra = width - natural;
    std::size_t total = 0;
    if (extra > 0.0 && unit > 0.0 && joins > 0) {
        double budget = gaps > 0 ? extra / static_cast<double>(joins + gaps) * static_cast<double>(joins) : extra;
        total = static_cast<std::size_t>(std::floor(budget / unit));
    }
    std::size_t per = joins > 0 ? total / joins : 0;
    std::size_t rem = joins > 0 ? total % joins : 0;
    double rest = extra - static_cast<double>(total) * unit;
    double spacing = gaps > 0 ? rest / static_cast<double>(gaps) : spaces > 0 ? rest / static_cast<double>(spaces) : 0.0;
    return {per, rem, spacing};
}

}

#endif
