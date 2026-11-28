#!/usr/bin/perl
use strict;
use warnings;
use DBI;

my $dbh = DBI->connect("dbi:SQLite:dbname=hyperbrowse.db","","") or die $DBI::errstr;
my ($action, $arg1, $arg2) = @ARGV;
$action //= 'list';

if ($action eq 'add' && $arg1) {
    my $sth = $dbh->prepare("INSERT INTO school_news (headline, summary) VALUES (?, ?)");
    $sth->execute($arg1, $arg2 // 'School update');
    print "Added news: $arg1\n";
} elsif ($action eq 'clear') {
    $dbh->do("DELETE FROM school_news");
    print "Cleared all news.\n";
} else {
    my $sth = $dbh->prepare("SELECT id, headline, summary FROM school_news ORDER BY id DESC");
    $sth->execute();
    while (my @r = $sth->fetchrow_array) {
        print "$r|$r|$r\n";
    }
}
$dbh->disconnect();
