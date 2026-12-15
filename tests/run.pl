use strict;
use warnings;
use FindBin;
use lib "$FindBin::Bin/..";
use JSON::PP;
use psg1102r1;

binmode STDOUT, ':encoding(UTF-8)';

my $cases = do {
    local $/;
    open my $f, '<:raw', "$FindBin::Bin/psg1102r1-cases.json" or die $!;
    decode_json(<$f>);
};

my $bad = 0;
for my $c (@{ $cases->{lines} }) {
    my @got = psg1102r1_B_b__Setting_of_the_Line($c->{text});
    my $want = $c->{lines};
    my $ok = @got == @$want;
    for my $k (0 .. $#got) {
        last unless $ok;
        my $w = $want->[$k];
        $ok = $got[$k]{text} eq $w->{text} && $got[$k]{tabs} == $w->{tabs} && $got[$k]{justify} == ($w->{justify} ? 1 : 0);
    }
    unless ($ok) {
        $bad++;
        print "lines $c->{text}\n";
    }
}
for my $c (@{ $cases->{width} }) {
    if (abs(psg1102r1_B_b__Width($c->{available}, $c->{tabs}, $c->{tabWidth}) - $c->{out}) > 1e-9) {
        $bad++;
        print "width $c->{available}\n";
    }
}
for my $c (@{ $cases->{spacing} }) {
    if (abs(psg1102r1_B_b__Spacing($c->{width}, $c->{natural}, $c->{gaps}) - $c->{out}) > 1e-9) {
        $bad++;
        print "spacing $c->{width}\n";
    }
}
for my $c (@{ $cases->{sinister} }) {
    my ($x, $y) = psg1102r1_B_b__Sinister_End($c->{x0}, $c->{y0}, $c->{width}, $c->{mode}, $c->{line});
    if (abs($x - $c->{x}) > 1e-9 || abs($y - $c->{y}) > 1e-9) {
        $bad++;
        print "sinister $c->{mode} $c->{line}\n";
    }
}
for my $c (@{ $cases->{scaling} }) {
    my ($k, $s) = psg1102r1_B_b__Proportional_Scaling($c->{width}, $c->{letters}, $c->{spaces}, $c->{gaps});
    if (abs($k - $c->{k}) > 1e-9 || abs($s - $c->{s}) > 1e-9) {
        $bad++;
        print "scaling $c->{width}\n";
    }
}
for my $c (@{ $cases->{cursive} }) {
    my ($per, $rem, $spacing) = psg1102r1_B_b__Cursive_Justification($c->{width}, $c->{natural}, $c->{joins}, $c->{gaps}, $c->{spaces}, $c->{unit});
    if ($per != $c->{per} || $rem != $c->{rem} || abs($spacing - $c->{spacing}) > 1e-9) {
        $bad++;
        print "cursive $c->{width}\n";
    }
}
my @list = psg1102r1_Table_B_3__Properties;
my %p = @list;
for my $k (sort keys %{ $cases->{properties} }) {
    my $v = $cases->{properties}{$k};
    my $ok = $k eq 'count' ? @list / 2 == $v && keys %p == $v : defined $p{$k} && $p{$k} eq $v;
    unless ($ok) {
        $bad++;
        print "property $k\n";
    }
}
print $bad ? "perl: $bad failed\n" : "perl: ok\n";
exit($bad ? 1 : 0);
