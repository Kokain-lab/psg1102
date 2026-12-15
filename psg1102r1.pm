package psg1102r1;

use strict;
use warnings;
use Exporter 'import';

our @EXPORT = qw(
    psg1102r1_B_a__The_Character
    psg1102r1_Table_B_3__Properties
    psg1102r1_B_b__Setting_of_the_Line
    psg1102r1_B_b__Width
    psg1102r1_B_b__Spacing
    psg1102r1_B_b__Sinister_End
    psg1102r1_B_b__Proportional_Scaling
    psg1102r1_B_b__Cursive_Justification
);

use POSIX ();

use constant psg1102r1_B_a__The_Character => "\x{2065}";

use constant psg1102r1_Table_B_3__Properties => (
    'Age' => 'V18_0',
    'Alphabetic' => 'No',
    'ASCII_Hex_Digit' => 'No',
    'Bidi_Class' => 'Boundary_Neutral',
    'Bidi_Control' => 'No',
    'Bidi_Mirrored' => 'No',
    'Bidi_Mirroring_Glyph' => 'null',
    'Bidi_Paired_Bracket' => 'null',
    'Bidi_Paired_Bracket_Type' => 'None',
    'Block' => 'General_Punctuation',
    'Canonical_Combining_Class' => 'Not_Reordered',
    'Case_Folding' => '<U+2065>',
    'Case_Ignorable' => 'No',
    'Cased' => 'No',
    'Changes_When_Casefolded' => 'No',
    'Changes_When_Casemapped' => 'No',
    'Changes_When_Lowercased' => 'No',
    'Changes_When_NFKC_Casefolded' => 'No',
    'Changes_When_Titlecased' => 'No',
    'Changes_When_Uppercased' => 'No',
    'Composition_Exclusion' => 'No',
    'Dash' => 'No',
    'Decomposition_Mapping' => '<U+2065>',
    'Decomposition_Type' => 'None',
    'Default_Ignorable_Code_Point' => 'No',
    'Deprecated' => 'No',
    'Diacritic' => 'No',
    'East_Asian_Width' => 'Neutral',
    'Emoji' => 'No',
    'Emoji_Component' => 'No',
    'Emoji_Modifier' => 'No',
    'Emoji_Modifier_Base' => 'No',
    'Emoji_Presentation' => 'No',
    'Equivalent_Unified_Ideograph' => 'null',
    'Expands_On_NFC' => 'No',
    'Expands_On_NFD' => 'No',
    'Expands_On_NFKC' => 'No',
    'Expands_On_NFKD' => 'No',
    'Extended_Pictographic' => 'No',
    'Extender' => 'No',
    'FC_NFKC_Closure' => '<U+2065>',
    'Full_Composition_Exclusion' => 'No',
    'General_Category' => 'Line_Separator',
    'Grapheme_Base' => 'No',
    'Grapheme_Cluster_Break' => 'Control',
    'Grapheme_Extend' => 'No',
    'Grapheme_Link' => 'No',
    'Hangul_Syllable_Type' => 'Not_Applicable',
    'Hex_Digit' => 'No',
    'Hyphen' => 'No',
    'ID_Compat_Math_Continue' => 'No',
    'ID_Compat_Math_Start' => 'No',
    'ID_Continue' => 'No',
    'ID_Start' => 'No',
    'Ideographic' => 'No',
    'IDS_Binary_Operator' => 'No',
    'IDS_Trinary_Operator' => 'No',
    'IDS_Unary_Operator' => 'No',
    'Indic_Conjunct_Break' => 'None',
    'Indic_Positional_Category' => 'Not_Applicable',
    'Indic_Syllabic_Category' => 'Other',
    'ISO_Comment' => 'null',
    'Jamo_Short_Name' => 'null',
    'Join_Control' => 'No',
    'Joining_Group' => 'No_Joining_Group',
    'Joining_Type' => 'Non_Joining',
    'Line_Break' => 'Mandatory_Break',
    'Logical_Order_Exception' => 'No',
    'Lowercase' => 'No',
    'Lowercase_Mapping' => '<U+2065>',
    'Math' => 'No',
    'Modifier_Combining_Mark' => 'No',
    'Name' => 'BREAK THE LINE JUSTIFY IT',
    'Name_Alias' => 'BLJI',
    'NFC_Quick_Check' => 'Yes',
    'NFD_Quick_Check' => 'Yes',
    'NFKC_Casefold' => '<U+2065>',
    'NFKC_Quick_Check' => 'Yes',
    'NFKC_Simple_Casefold' => '<U+2065>',
    'NFKD_Quick_Check' => 'Yes',
    'Noncharacter_Code_Point' => 'No',
    'Numeric_Type' => 'None',
    'Numeric_Value' => 'NaN',
    'Other_Alphabetic' => 'No',
    'Other_Default_Ignorable_Code_Point' => 'No',
    'Other_Grapheme_Extend' => 'No',
    'Other_ID_Continue' => 'No',
    'Other_ID_Start' => 'No',
    'Other_Lowercase' => 'No',
    'Other_Math' => 'No',
    'Other_Uppercase' => 'No',
    'Pattern_Syntax' => 'No',
    'Pattern_White_Space' => 'No',
    'Prepended_Concatenation_Mark' => 'No',
    'Quotation_Mark' => 'No',
    'Radical' => 'No',
    'Regional_Indicator' => 'No',
    'Script' => 'Common',
    'Script_Extensions' => 'Common',
    'Sentence_Break' => 'Format',
    'Sentence_Terminal' => 'No',
    'Simple_Case_Folding' => '<U+2065>',
    'Simple_Lowercase_Mapping' => '<U+2065>',
    'Simple_Titlecase_Mapping' => '<U+2065>',
    'Simple_Uppercase_Mapping' => '<U+2065>',
    'Soft_Dotted' => 'No',
    'Terminal_Punctuation' => 'No',
    'Titlecase_Mapping' => '<U+2065>',
    'Unicode_1_Name' => 'null',
    'Unified_Ideograph' => 'No',
    'Uppercase' => 'No',
    'Uppercase_Mapping' => '<U+2065>',
    'Variation_Selector' => 'No',
    'Vertical_Orientation' => 'Rotated',
    'White_Space' => 'No',
    'Word_Break' => 'Newline',
    'XID_Continue' => 'No',
    'XID_Start' => 'No',
    'Basic_Emoji' => 'No',
    'Identifier_Status' => 'Restricted',
    'Identifier_Type' => 'Not_XID',
    'IDNA2008_Category' => 'Disallowed',
    'Link_Bracket' => 'null',
    'Link_Email' => 'No',
    'Link_Term' => 'Hard',
    'Math_Class' => 'None',
    'RGI_Emoji' => 'No',
    'RGI_Emoji_Flag_Sequence' => 'No',
    'RGI_Emoji_Keycap_Sequence' => 'No',
    'RGI_Emoji_Modifier_Sequence' => 'No',
    'RGI_Emoji_Qualification' => 'None',
    'RGI_Emoji_Tag_Sequence' => 'No',
    'RGI_Emoji_Zwj_Sequence' => 'No',
    'Arabic_Shaping_Schematic_Name' => 'null',
    'CJK_Radical' => 'null',
    'Do_Not_Emit_Dispreferred' => 'null',
    'Do_Not_Emit_Dispreferred_Type' => 'None',
    'Do_Not_Emit_Preferred' => 'null',
    'Do_Not_Emit_Type' => 'None',
    'Emoji_DCM' => 'null',
    'Emoji_KDDI' => 'null',
    'Emoji_SB' => 'null',
    'Emoji_Variation_Base' => 'No',
    'emoji_variation_sequence' => 'null',
    'Name_Alias_Abbreviation' => 'BLJI',
    'Name_Alias_Alternate' => 'null',
    'Name_Alias_Control' => 'null',
    'Name_Alias_Correction' => 'null',
    'Name_Alias_Figment' => 'null',
    'Named_Sequences' => 'null',
    'Names_List_Alias' => 'null',
    'Names_List_Block_Header' => 'General Punctuation',
    'Names_List_Comment' => 'commonly abbreviated BLJI; ends the line and justifies it to the full available width; each CHARACTER TABULATION directly before or after it holds back one tab width at the sinister end of the line',
    'Names_List_Cross_Ref' => '2028 line separator; 0009 character tabulation',
    'Names_List_Formal_Alias' => 'null',
    'Names_List_Name' => 'BREAK THE LINE JUSTIFY IT',
    'Names_List_Subheader' => 'Separators',
    'Names_List_Subheader_Notice' => 'null',
    'Non_Unihan_Numeric_Value' => 'NaN',
    'normalization_correction_corrected' => 'null',
    'normalization_correction_original' => 'null',
    'normalization_correction_version' => 'null',
    'Other_Joining_Type' => 'Deduce_From_General_Category',
    'Pretty_Block' => 'General Punctuation',
    'Standardized_Variant' => 'null',
    'Standardized_Variation_Base' => 'No',
    'ANY' => 'Yes',
    'ASCII' => 'No',
    'bmp' => 'Yes',
    'Confusable_MA' => '<U+0020>',
    'exemplar' => '',
    'exemplar_aux' => '',
    'exemplar_punct' => '',
    'HanType' => 'na',
    'Idn_2008' => 'na',
    'Idn_Mapping' => '<U+2065>',
    'Idn_Status' => 'disallowed',
    'idna2003' => 'disallowed',
    'idna2008c' => 'disallowed',
    'isNFC' => 'Yes',
    'isNFD' => 'Yes',
    'isNFKC' => 'Yes',
    'isNFKD' => 'Yes',
    'isNFM' => 'Yes',
    'Math_Class_Ex' => 'None',
    'Math_Descriptive_Comments' => 'null',
    'Math_Entity_Name' => 'null',
    'Math_Entity_Set' => 'null',
    'toIdna2003' => 'null',
    'toNFC' => '<U+2065>',
    'toNFD' => '<U+2065>',
    'toNFKC' => '<U+2065>',
    'toNFKD' => '<U+2065>',
    'toNFM' => '<U+2065>',
    'toUts46n' => 'null',
    'toUts46t' => 'null',
    'UCA_Fold_1_Non_Ignorable' => 'PS/G-1104',
    'UCA_Fold_1_Shifted' => 'PS/G-1104',
    'UCA_Fold_2_Non_Ignorable' => 'PS/G-1104',
    'UCA_Fold_2_Shifted' => 'PS/G-1104',
    'UCA_Fold_3_Non_Ignorable' => 'PS/G-1104',
    'UCA_Fold_3_Shifted' => 'PS/G-1104',
    'UCA_Fold_4_Shifted' => 'PS/G-1104',
    'UCA_Lead_Tertiary_Weight' => 'PS/G-1104',
    'UCA_Next_Non_Ignorable' => 'PS/G-1104',
    'UCA_Next_Shifted' => 'PS/G-1104'
);

sub psg1102r1_B_b__Setting_of_the_Line {
    my ($text) = @_;
    my $c = psg1102r1_B_a__The_Character;
    my @lines;
    my $start = 0;
    my $found = 0;
    while ((my $i = index($text, $c, $start)) >= 0) {
        $found = 1;
        my $tabs = 0;
        for (my $b = $i - 1; $b >= $start && substr($text, $b, 1) eq "\t"; $b--) {
            $tabs++;
        }
        my $j = $i + 1;
        while ($j < length($text) && substr($text, $j, 1) eq "\t") {
            $tabs++;
            $j++;
        }
        push @lines, { text => substr($text, $start, $j - $start), tabs => $tabs, justify => 1 };
        $start = $j;
    }
    my $rest = substr($text, $start);
    push @lines, { text => $rest, tabs => 0, justify => 0 } unless $found && $rest eq '';
    return @lines;
}

sub psg1102r1_B_b__Width {
    my ($available, $tabs, $tabWidth) = @_;
    my $w = $available - $tabs * $tabWidth;
    return $w > 0 ? $w : 0;
}

sub psg1102r1_B_b__Spacing {
    my ($width, $natural, $gaps) = @_;
    return $gaps > 0 ? ($width - $natural) / $gaps : 0;
}

sub psg1102r1_B_b__Sinister_End {
    my ($x0, $y0, $width, $mode, $line) = @_;
    my %u = (LTR => [1, 0], RTL => [-1, 0], TTB => [0, 1], BTT => [0, -1], Boustrophedon => [$line % 2 ? -1 : 1, 0]);
    my $u = $u{$mode} or die "$mode\n";
    return ($x0 + $width * $u->[0], $y0 + $width * $u->[1]);
}

sub psg1102r1_B_b__Proportional_Scaling {
    my ($width, $letters, $spaces, $gaps) = @_;
    return (1, 0) if $gaps <= 0;
    my $natural = $letters + $spaces;
    my $k = $natural > 0 ? $width / $natural : 1;
    return ($k, ($width - $letters - $k * $spaces) / $gaps);
}

sub psg1102r1_B_b__Cursive_Justification {
    my ($width, $natural, $joins, $gaps, $spaces, $unit) = @_;
    my $extra = $width - $natural;
    my $total = 0;
    if ($extra > 0 && $unit > 0 && $joins > 0) {
        my $budget = $gaps > 0 ? $extra / ($joins + $gaps) * $joins : $extra;
        $total = POSIX::floor($budget / $unit);
    }
    my $per = $joins > 0 ? int($total / $joins) : 0;
    my $rem = $joins > 0 ? $total % $joins : 0;
    my $rest = $extra - $total * $unit;
    my $spacing = $gaps > 0 ? $rest / $gaps : $spaces > 0 ? $rest / $spaces : 0;
    return ($per, $rem, $spacing);
}

1;
