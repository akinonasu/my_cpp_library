#!/usr/bin/env perl
use strict;
use warnings;
use Cwd qw(getcwd);
use File::Basename qw(basename);

# 標準出力は追加テストのパスと実行する例の名前を 1 行ずつ。例の指定なしは全件。
my @smoke = qw(abc294_g abc383_c abc442_d abc256_e abc272_f abc293_e);
my $category = qr{algorithm|components|data_structure|geometry|graph|grid_graph|heuristic|math|string|utility};
my $runner = 'tests/atcoder/run_examples.sh';
my (@tests, @headers, %examples, %changed);

sub full {
    warn "AtCoder: all ($_[0]); new tests: " . scalar(@tests) . "\n";
    exit 0;
}

sub git {
    open my $fh, '-|', 'git', '-c', 'safe.directory=' . getcwd(), @_ or die "git: $!";
    local $/;
    my $data = <$fh>;
    close $fh or die "git $_[0] failed\n";
    return $data;
}

sub records {
    my @items = split /\0/, git(@_), -1;
    full('invalid git output') unless @items > 1 && pop(@items) eq '' && !grep { $_ eq '' } @items;
    return @items;
}

# pull_request がチェックアウトしたマージ結果と、その第 1 親だけを比較する。
my ($base, $head) = @ARGV;
full('missing SHA') unless @ARGV == 2 && $base =~ /\A[0-9a-f]{40}\z/ && $head =~ /\A[0-9a-f]{40}\z/;
full('unexpected checkout') unless git('rev-parse', 'HEAD', 'HEAD^1') eq "$head\n$base\n"
    && git('diff', '--name-only', '-z', 'HEAD', '--') eq '';

my @diff = records('diff', '--raw', '--no-abbrev', '--no-renames', '-z', $base, $head, '--');
my $oid = qr/(?!0{40})[0-9a-f]{40}/;
my ($runner_changed, $other);
while (@diff) {
    my ($info, $path) = splice @diff, 0, 2;
    full('invalid diff') unless defined $path;
    my $new = $info =~ /\A:000000 100644 0{40} $oid A\z/;
    if (!$new && $info !~ /\A:100644 100644 $oid $oid M\z/) {
        $other = 1;
        next;
    }
    next if $path =~ m{\A[\w./-]+\.md\z};
    if ($path =~ m{\Atests/atcoder/([a-z0-9_]+)\.cpp\z}) {
        $examples{$1} = 1;
    } elsif (!$new && $path eq $runner) {
        $runner_changed = 1;
        next;
    } elsif ($new && $path =~ m{\Atests/(?:$category)/[a-z0-9_]+_test\.cpp\z}) {
        push @tests, $path;
    } elsif ($new && $path =~ m{\A(?:$category|data_structure/(?:segtree|unionfind)|math/(?:polynomial|convolution))/[a-z0-9_]+\.hpp\z}) {
        push @headers, $path;
    } else {
        $other = 1;
    }
    $changed{$path} = 1;
}
print "$_\n" for @tests;
full('shared or unknown change') if $other;

# 基点側のシェルは実行しない。既存部分が完全一致し、末尾にリテラルの
# check だけを追記した場合に限り、対応するソースを個別に実行する。
if ($runner_changed) {
    my $before = git('show', "$base:$runner");
    my $after = git('show', "$head:$runner");
    full('runner changed') unless $before =~ /\n\z/ && index($after, $before) == 0;
    my $extra = substr($after, length $before);
    while ($extra =~ /\G\n*check ([a-z0-9_]+) '[^'\0]*' '[^'\0]*'\n/gc) {
        full('unmatched fixture') unless -f "tests/atcoder/$1.cpp";
        $examples{$1} = 1;
    }
    full('runner changed') unless (pos($extra) // 0) == length $extra;
}
full('no targets') unless %examples || @tests;

# 新しいヘッダは対応するテストの先頭で直接 include されるものだけ。
my %tested;
for my $test (@tests) {
    open my $fh, '<', $test or die "$test: $!";
    my $first = <$fh> // '';
    $tested{$1} = 1 if $first =~ /^#include "([^"]+\.hpp)"$/;
}
full('no direct test') if grep { !$tested{$_} } @headers;

# 既存コードの探索先を変えないことを保守的に確認する。別の .cpp の
# include、マクロ・行継続等の解釈が必要な場合は依存関係を推測しない。
my %names = map { basename($_) => 1 } @headers;
my $hpp = qr{"([./A-Za-z0-9_]+\.hpp)"};
my @files = %changed ? records('ls-files', '-s', '-z') : ();
for my $entry (@files) {
    full('unexpected file type') unless $entry =~ /\A100(?:644|755) $oid 0\t(.+)\z/;
    my $path = $1;
    full('unexpected header') if $path =~ /\.(?:h|gch)\z/;
    next if $changed{$path} || $path !~ /\.(?:hpp|cpp)\z/;
    open my $fh, '<', $path or die "$path: $!";
    while (<$fh>) {
        next if m{^#include <(?:[a-z0-9_]+(?:\.h)?|bits/stdc\+\+\.h)>$};
        # Linux の既知のシステムヘッダだけを許可し、ライブラリの angle include は既存と同じ衝突判定へ。
        next if m{^#include <sys/(?:resource|wait)\.h>$};
        if (/^#include $hpp$/ || /^#if __has_include\($hpp\)$/ || m{^#include <(utility/debug\.hpp)>$}) {
            full('possible include shadowing') if $names{basename($1)};
            next;
        }
        full('ambiguous directive') if /\\\s*$|%:|\?\?=|\0|\r/;
        next if m{^\s*//} && !m{\*/};
        full("ambiguous include at $path:$.") if /__has_|include|import|embed/ || m{(?:^\s*#|\*/).*##};
    }
    die "$path: $!" unless eof $fh;
}

$examples{$_} = 1 for @smoke;
warn "AtCoder: " . scalar(keys %examples) . " selected; new tests: " . scalar(@tests) . "\n";
print "$_\n" for sort keys %examples;
