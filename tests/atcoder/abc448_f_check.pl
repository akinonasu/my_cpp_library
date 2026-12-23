use strict;
use warnings;

# 公式の出力例との一致ではなく、出発点・順列・帰路を含む距離を検査する。
my ($input, $output) = @ARGV;
open my $in, '<', $input or die "$input: $!";
my $n = 0 + <$in>;
my @p = map { [split ' ', scalar <$in>] } 1 .. $n;
open my $out, '<', $output or die "$output: $!";
my @tour = map { split ' ' } <$out>;
die "expected $n locations starting at 1\n" unless @tour == $n && $tour[0] eq '1';
my %seen;
for my $v (@tour) {
    die "invalid or repeated location: $v\n" unless $v =~ /\A[1-9][0-9]*\z/ && $v <= $n && !$seen{$v}++;
}
my $distance = 0;
for my $i (0 .. $n - 1) {
    my ($a, $b) = @p[$tour[$i] - 1, $tour[($i + 1) % $n] - 1];
    $distance += abs($a->[0] - $b->[0]) + abs($a->[1] - $b->[1]);
}
die "tour too long: $distance\n" if $distance > 10_000_000_000;
