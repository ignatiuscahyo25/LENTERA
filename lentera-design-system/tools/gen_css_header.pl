#!/usr/bin/perl
# Generates esp32-code/LENTERA_Transmitter/lentera_design_css.h from the design
# system's tokens.css + components.css, minified, as one PROGMEM C string.
# Usage (from repo root): perl lentera-design-system/tools/gen_css_header.pl
use strict; use warnings;

my $src = "lentera-design-system/lentera-design";
my $out = "esp32-code/LENTERA_Transmitter/lentera_design_css.h";
my $css = "";
for my $f ("$src/tokens.css", "$src/components.css") {
  open(my $fh, "<", $f) or die "cannot read $f: $!";
  local $/; $css .= <$fh> . "\n"; close $fh;
}
$css =~ s{/\*.*?\*/}{}gs;          # comments
$css =~ s/\s+/ /g;                 # collapse whitespace
$css =~ s/\s*([{};,>])\s*/$1/g;    # spaces around punctuation
$css =~ s/:\s+/:/g;
$css =~ s/;\}/}/g;
$css =~ s/^\s+|\s+$//g;
# Firmware helpers (token values only, no hard-coded colours).
$css .= ".lt-card>.lt-motif:first-child{margin:calc(var(--space-5)*-1) calc(var(--space-5)*-1) 0;"
      . "border-radius:var(--radius-lg) var(--radius-lg) 0 0}.lt-hide{display:none}.lt-center{text-align:center}";
die "dark mode found in design CSS" if $css =~ /prefers-color-scheme:\s*dark/;
(my $c = $css) =~ s/\\/\\\\/g;
$c =~ s/"/\\"/g;
open(my $o, ">", $out) or die "cannot write $out: $!";
print $o "// GENERATED from lentera-design-system/lentera-design/{tokens.css,components.css}.\n";
print $o "// Do not edit by hand: run perl lentera-design-system/tools/gen_css_header.pl\n";
print $o "// Appended: card-edge motif placement, .lt-hide and .lt-center (token values only).\n";
print $o "#pragma once\nstatic const char LENTERA_DESIGN_CSS[] PROGMEM =\n\"$c\";\n";
close $o;
printf "wrote %s (%d bytes of CSS)\n", $out, length $css;
