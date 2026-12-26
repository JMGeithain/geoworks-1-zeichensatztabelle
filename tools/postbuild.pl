#!/usr/bin/perl
use strict;
use warnings;
use lib (($ENV{SDK} || "../pcgeos-1-sdk-v2") . "/tools/lib");
use PCGEOS::Geos1::Format qw(from_bytes);
use PCGEOS::Geos1::Writer qw(build_geode);
use PCGEOS::Ensemble12::Objects qw(object_block text_moniker SAME_BLOCK);
use File::Basename qw(dirname);

my ($in, $out, $icon_dir, $w, $h) = @ARGV;
die "usage: postbuild.pl input.geo output.geo icon_dir width height\n" unless $h;
# Datei als Ganzes binaer lesen; alle Aenderungen passieren danach im
# Speicher auf dem Byte-String.
sub slurp { open my $f, '<:raw', $_[0] or die "$_[0]: $!"; local $/; <$f> }
# 16-Bit-Wort an einer Stelle ersetzen (little endian, wie GEOS es
# erwartet); Grundbaustein aller Patches hier.
sub set16 { my ($r,$at,$v)=@_; substr($$r,$at,2)=pack('v',$v) }
# Basis-Offset einer Ressource im GEO finden, damit Patches relativ
# dazu rechnen statt mit festen Dateipositionen.
sub base {
    my ($ord,%o)=@_;
    pack('v14',0x3000,$ord,0,8,0,0,@{$o{sibling}//[0,0]},
      @{$o{child}//[0,0]},$o{moniker}//0,$o{accel}//0,$o{hints}//0,$o{states}//0xc000)
}
# Beschriftung eines Objekts bauen: Kopf mit Hotkey-Position, dann der
# Text mit Null am Ende.
sub moniker { my ($text,$mn)=@_; pack('vvCC',1,0,0,$mn//0xff).$text."\0" }

my $g = from_bytes(slurp($in), $in);
my @res = map {{ data=>$_->{data}, flags=>$_->{flags},
    relocations=>[map {[$_->{info},$_->{extra},$_->{offset}]} @{$_->{relocations}}] }}
    @{$g->{resources}};
die "expected the 5 ensemble12 resources\n" unless @res == 5;

my $nm = ord(substr($res[1]{data},0x46,1));
# the app keeps its variables from DGROUP offset 0xAC on
die "process methods overlap the application data\n" if 0x52+6*$nm > 0xAC;
my $code = $res[2]{data};
my $vt = index($code,'G1VISCLS');
die "G1VISCLS table missing\n" if $vt < 0;
my $vn = unpack('v',substr($code,$vt+8,2));
my @vm = unpack("v$vn",substr($code,$vt+10,2*$vn));
my @vh = unpack("v$vn",substr($code,$vt+10+2*$vn,2*$vn));
my $vis_class = 0x100;
{
    my $dg = $res[1]{data};
    die "DGROUP must be 256 bytes\n" unless length($dg)==0x100;
    my $cls=pack('v9',0xa3,0xa3,4,$vn,0x56,0,0,0,0x0300).pack("v$vn",@vm);
    my @rel=([0x11,0,$vis_class],[0x12,0,$vis_class+2]);
    for my $i (0..$vn-1) {
        push @rel,[0x22,0,$vis_class+length($cls)+2];
        $cls.=pack('vv',$vh[$i],2);
    }
    $cls.="\0" x ((16-length($cls)%16)%16);
    $res[1]{data}=$dg.$cls;
    push @{$res[1]{relocations}},@rel;
    substr($res[1]{data},0x14,2)=pack('v',length($res[1]{data}));
}

my ($primary_h,$title_h,$view_h,$app_h)=(0x24,0x26,0x28,0x24);
my $vis_res=11; # resources 5 through 10 are the six app icon monikers
my $primary=base(88,sibling=>[$app_h|1,0x1004],child=>[$view_h,SAME_BLOCK],moniker=>$title_h)."\0" x 5;
set16(\$primary,0x1c,0x22); set16(\$primary,0x1e,0x80);
my $mkview=sub {
    my $sib=shift;
    my $v=base(75,sibling=>$sib); $v.="\0" x (71-length($v));
    my %f=(0x20=>1,0x24=>1,0x2a=>15,0x2e=>0x8000,0x32=>$w,0x34=>$h,
      0x36=>$w,0x38=>$h,0x3a=>10,0x3c=>10,0x3e=>20,0x40=>15,0x44=>0x1000);
    set16(\$v,$_,$f{$_}) for keys %f;
    substr($v,0x46,1)=pack('C',1);
    return $v;
};
my $check=object_block(3,{
    $primary_h=>[$primary,3],
    $title_h=>[text_moniker($g->{long_name}),2],
    $view_h=>[$mkview->([$primary_h|1,SAME_BLOCK]),7]
},6);
die "interface block differs from the SDK output\n" unless $check eq $res[3]{data};
# Window size at startup fitted to the content: window hint 0x4041 with 7,2 on
# the primary, as in Schnecke and Rechner. Without it GeoWorks opens the main
# window almost screen-sized.
my $primary_hints=0xb4;
set16(\$primary,0x18,$primary_hints);

my ($filemenu,$filemenu_m,$filemenu_hints)=(0x2a,0x2c,0x2e);
# "Hilfe" is no longer a drawn page: it has its own menu with a real help
# window (see below), exactly like GeoZeit.
# "Info" is a real dialog now (see below); its trigger goes to the process
# (output 0 / 0x1000, message 0x0C03), the others to the VisContent.
my @file_items=(['Zeichen kopieren',0x0c21,8],["Info \x9fber $g->{long_name}",0x0c03,0]);
my @file_chunks=map { [0x30+$_*4,0x32+$_*4] } 0..$#file_items;
my ($fontmenu,$fontmenu_m,$fontmenu_hints)=(0x40,0x42,0x44);
my @font_items=(['Berkeley',0x0c10],['Roman',0x0c11],['Sans',0x0c12],['Mono',0x0c13],
                ['Weitere Schriften...',0x0c16]);
my @font_chunks=map { [0x46+$_*4,0x48+$_*4] } 0..$#font_items;
my ($tb,$tb_hints)=(0x74,0x72);
# Help menu and help window, taken over from GeoZeit (tools/postbuild.pl there):
# a GenInteraction (attrs 0x42) in the "Hilfe" menu opens by itself as a
# dialog; inside a GenTextDisplay with character and paragraph runs (built by
# tools/gen_helptext.py from tools/help_de.txt) and the buttons Seite hoch /
# Seite runter (0x226B/0x226C to the text) and Schliessen.
my ($hm,$hm_m,$hm_hints,$ht,$ht_m)=(0x76,0x78,0x7a,0x7c,0x7e);
my %H=(dlgh=>0x80,text=>0x82,texth=>0x84,txt=>0x86,crun=>0x88,cel=>0x8a,prun=>0x8c,pel=>0x8e,
       bar=>0x90,barh=>0x92,up=>0x94,upm=>0x96,dn=>0x98,dnm=>0x9a,cl=>0x9c,clm=>0x9e);
my $help_dir=dirname($out);
# "Info ueber Zeichensatz Tabelle", taken over from BeispielApp 2.4: a GenSummons
# (84) in an invisible group (0x0C); GeoWorks centres it on the screen. Inside
# a GenView of fixed size ($iw x $ih, output = process; app/info.inc paints the
# centred text and the logo) and the reply bar (0x4042) with "OK" (default 0x4003,
# state 0x80 closes, message 0x0C04; moniker byte 0xFE = cancel button: ESC).
# D_DLG in app/zgtab.nasm must be $I{dlg}.
my ($iw,$ih)=(360,262);
my %I=(grp=>0xa0,dlg=>0xa2,dlg_m=>0xa4,dlg_h=>0xa6,iview=>0xa8,bar=>0xaa,bar_h=>0xac,
       ok=>0xae,ok_m=>0xb0,ok_h=>0xb2);
my $view=$mkview->([$filemenu,SAME_BLOCK]);
# Match Bounce.GEO's GVI attributes. The former 0xd010 value let this view
# expand with the desktop and made the app appear maximized at startup.
set16(\$view,0x2e,0x8000);
set16(\$view,0x42,0x22);
set16(\$view,0x44,0x1000|$vis_res);
# Keep Bounce's separate preferred and maximum size fields. Set the preferred
# drawing area to the app's canvas; permit only a small resize margin.
set16(\$view,0x36,$w+20);
set16(\$view,0x38,$h+10);
my %chunks=(
    $primary_h=>[$primary,3],
    $title_h=>[text_moniker($g->{long_name}),2],
    $view_h=>[$view,7],
    # Datei menu as in GeoZeit and Rechner: hint 0x4047 makes it the Motif file
    # menu (title "Datei" from the UI), which adds "Verlassen" by itself.
    $filemenu=>[base(80,sibling=>[$fontmenu,SAME_BLOCK],child=>[$file_chunks[0][0],SAME_BLOCK],hints=>$filemenu_hints).pack('C',2),3],
    $filemenu_m=>["\0",2],
    $filemenu_hints=>[pack('v8',0x4005,4,0x4047,4,0x4006,4,0x4007,4),2],
    $fontmenu=>[base(80,sibling=>[$hm,SAME_BLOCK],child=>[$font_chunks[0][0],SAME_BLOCK],moniker=>$fontmenu_m,hints=>$fontmenu_hints).pack('C',2),3],
    $fontmenu_m=>[moniker('Schrift',5),2],
    $fontmenu_hints=>[pack('vv',0x4005,4),2]
);
# A real GEOS toolbar, with native GenTrigger buttons. GeoZeit uses the same
# GenInteraction/GenTrigger pattern rather than drawing button-looking text.
my @tools=(['Weitere Schriften...',0x0c16],['Zeichen kopieren',0x0c21]);
$chunks{$tb}=[base(80,sibling=>[$primary_h|1,SAME_BLOCK],child=>[0x68,SAME_BLOCK],hints=>$tb_hints).pack('C',2),3];
$chunks{$tb_hints}=[pack('vv',0x402b,4),2];
for my $i (0..$#tools) {
    my ($label,$msg)=@{$tools[$i]};
    my $th=0x68+4*$i; my $mh=$th+2;
    my $sibling=$i<$#tools ? [$th+4,SAME_BLOCK] : [$tb|1,SAME_BLOCK];
    $chunks{$th}=[base(68,sibling=>$sibling,moniker=>$mh,states=>0xc004).pack('vvv',0x22,0x1000|$vis_res,$msg),7];
    $chunks{$mh}=[moniker($label,0xff),2];
}
for my $i (0..$#file_items) {
    my ($label,$msg,$mnemonic)=@{$file_items[$i]};
    my ($trigger,$mh)=@{$file_chunks[$i]};
    # the invisible info group is the last child of the Datei menu
    my $sibling=$i<$#file_items ? [$file_chunks[$i+1][0],SAME_BLOCK] : [$I{grp},SAME_BLOCK];
    my @output=$msg==0x0c03 ? (0,0x1000) : (0x22,0x1000|$vis_res);
    $chunks{$trigger}=[base(68,sibling=>$sibling,moniker=>$mh,states=>0xc004).pack('vvv',@output,$msg),7];
    $chunks{$mh}=[moniker($label,$mnemonic),2];
}
for my $i (0..$#font_items) {
    my ($label,$msg)=@{$font_items[$i]};
    my ($trigger,$mh)=@{$font_chunks[$i]};
    my $sibling=$i<$#font_items ? [$font_chunks[$i+1][0],SAME_BLOCK] : [$fontmenu|1,SAME_BLOCK];
    # Send the action to the custom VisContent object, which owns the table
    # and handles these font-selection messages directly.
    $chunks{$trigger}=[base(68,sibling=>$sibling,moniker=>$mh,states=>0xc004).pack('vvv',0x22,0x1000|$vis_res,$msg),7];
    $chunks{$mh}=[moniker($label,0),2];
}
$chunks{$hm}=[base(80,sibling=>[$tb,SAME_BLOCK],child=>[$ht,SAME_BLOCK],moniker=>$hm_m,hints=>$hm_hints).pack('C',2),3];
$chunks{$hm_m}=[moniker('Hilfe',0),2];
$chunks{$hm_hints}=[pack('vv',0x4005,4),2];
$chunks{$ht}=[base(80,sibling=>[$hm|1,SAME_BLOCK],child=>[$H{text},SAME_BLOCK],moniker=>$ht_m,hints=>$H{dlgh}).pack('C',0x42),3];
$chunks{$ht_m}=[moniker('Hilfe zu Zeichensatz Tabelle',0),2];
$chunks{$H{dlgh}}=[pack('v8',0x4041,0x10,0x10c7,0x1081,0,0,0x8300,0x8300),2];
$chunks{$H{text}}=[base(85,sibling=>[$H{bar},SAME_BLOCK],hints=>$H{texth}).pack('v10',$H{txt},$H{crun},$H{prun},0,0,0x00c2,0xffff,0,0x01c0,16).pack('CC',0x22,0xc2),3];
$chunks{$H{texth}}=[pack('v4',0x4200,8,0x600f,0),2];
$chunks{$H{$_}}=[slurp("$help_dir/help_$_.bin"),2] for qw(txt crun cel prun pel);
$chunks{$H{bar}}=[base(80,sibling=>[$ht|1,SAME_BLOCK],child=>[$H{up},SAME_BLOCK],hints=>$H{barh}).pack('C',0x82),3];
$chunks{$H{barh}}=[pack('vv',0x4042,4),2];
$chunks{$H{up}}=[base(68,sibling=>[$H{dn},SAME_BLOCK],moniker=>$H{upm}).pack('vvv',$H{text},SAME_BLOCK,0x226b),3];
$chunks{$H{upm}}=[moniker('Seite hoch',0xff),2];
$chunks{$H{dn}}=[base(68,sibling=>[$H{cl},SAME_BLOCK],moniker=>$H{dnm}).pack('vvv',$H{text},SAME_BLOCK,0x226c),3];
$chunks{$H{dnm}}=[moniker('Seite runter',0xff),2];
# ESC closes the help window too: moniker byte 0xFE marks the cancel button
# (as the Resource Editor sets it), plus the ESC accelerator 0x0F1B - the same
# pattern as the OK button of the info dialog (BeispielApp 2.4).
$chunks{$H{cl}}=[base(68,sibling=>[$H{bar}|1,SAME_BLOCK],moniker=>$H{clm},accel=>0x0f1b,states=>0xc080).pack('vvv',0,0,0),3];
$chunks{$H{clm}}=[moniker("Schlie\xa7en",0xfe),2];
# The group hangs in the Datei menu; the process opens the dialog itself (0x4197).
$chunks{$I{grp}}=[base(80,sibling=>[$filemenu|1,SAME_BLOCK],child=>[$I{dlg},SAME_BLOCK]).pack('C',0x0c),3];
$chunks{$I{dlg}}=[base(84,sibling=>[$I{grp}|1,SAME_BLOCK],child=>[$I{iview},SAME_BLOCK],moniker=>$I{dlg_m},hints=>$I{dlg_h}).pack('C12',0x62,(0)x10,0x80),3];
$chunks{$I{dlg_m}}=[moniker("Info \x9fber $g->{long_name}",0xff),2];
$chunks{$I{dlg_h}}=[pack('v4',0x401d,4,0x402a,4),2];
$chunks{$I{iview}}=[$mkview->([$I{bar},SAME_BLOCK],$iw,$ih),7];
{ my $v=$chunks{$I{iview}}[0]; set16(\$v,0x32,$iw); set16(\$v,0x34,$ih); set16(\$v,0x36,$iw); set16(\$v,0x38,$ih); $chunks{$I{iview}}[0]=$v; }
$chunks{$I{bar}}=[base(80,sibling=>[$I{dlg}|1,SAME_BLOCK],child=>[$I{ok},SAME_BLOCK],hints=>$I{bar_h}).pack('C',0x02),3];
$chunks{$I{bar_h}}=[pack('vv',0x4042,4),2];
$chunks{$I{ok}}=[base(68,sibling=>[$I{bar}|1,SAME_BLOCK],moniker=>$I{ok_m},accel=>0x0f1b,hints=>$I{ok_h},states=>0xc080).pack('vvv',0,0x1000,0x0c04),7];
$chunks{$I{ok_m}}=[moniker('OK',0xfe),2];
$chunks{$I{ok_h}}=[pack('vv',0x4003,4),2];
$chunks{$primary_hints}=[pack('v2',0x4041,8).pack('v2',7,2),2];
die "file menu chunks overlap the font menu\n" if $file_chunks[-1][1]>=$fontmenu;
die "font menu chunks overlap the toolbar\n" if $font_chunks[-1][1]>=0x68;
$chunks{$view_h}[0]=$view;
my $chunk_count=($primary_hints+2-0x20)/2;
$chunk_count++ if $chunk_count%2;
$res[3]{data}=object_block(3,\%chunks,$chunk_count);

# Application icon monikers generated from the supplied icon_zst.pcx.
my $token=pack('H*',substr($g->{token_hex},0,8));
my $app=pack('v14',0x3000,71,0,8,0,0,0,0,0x24,0x1003,0x2a,0,0,0x4000);
$app.="\0" x (198-length($app));
set16(\$app,28,0x28); substr($app,30,4)=$token; substr($app,197,1)=pack('C',0x80);
my @icon_types=([5,0x20c6],[6,0x20c1],[7,0x10c6],[8,0x10c1],[9,0x20e1],[10,0x10e1]);
my $icon_list=pack('vvv',0x1081,0x26,0x4000);
$icon_list.=pack('vvv',$_->[1],0x22,0x1000|$_->[0]) for @icon_types;
$res[4]{data}=object_block(4,{
    0x24=>[$app,3], 0x26=>[text_moniker($g->{long_name}),2],
    0x28=>[pack('v4',0x24,0x1003,0,0),2], 0x2a=>[$icon_list,2]
},6);
for my $it (@icon_types) {
    my ($resid)=@$it;
    my $blk=object_block($resid,{0x22=>[slurp("$icon_dir/mon_$resid.bin"),2]},2);
    substr($blk,4,2)=pack('v',0xc000);
    push @res,{data=>$blk,flags=>0x1c7a,relocations=>[[0x23,0,0]]};
}

my $inst=pack('H*','01600000060000000000f3018f01d878f000000000000000000000000000000000020000000000000046000d1000000000000000000000000000aa00a900000000000000ac00ab00000000000000b200b100000000000000b400b300');
my $at=index($inst,pack('vv',0x46,0x100d));
die "view link not found in the Vis instance\n" if $at<0;
substr($inst,$at,4)=pack('vv',0x28,0x1003);
substr($inst,10,4)=pack('vv',$w-1,$h-1);
my $vis=object_block($vis_res,{0x22=>[$inst,3]},2);
my $fp=unpack('v',substr($vis,0x20,2));
substr($vis,$fp+1,1)=pack('C',3);
push @res,{data=>$vis,flags=>0x41a,relocations=>[[0x23,0,0]]};

my $new=build_geode(
    name=>$g->{name}, extension=>$g->{extension}, long_name=>$g->{long_name},
    token=>pack('H*',substr($g->{token_hex},0,8)), attributes=>$g->{attributes},
    file_type=>1, release=>$g->{release}, protocol=>$g->{protocol},
    kernel_protocol=>$g->{kernel_protocol}, udata_size=>4096, resources=>\@res,
    imports=>[map {{name=>$_->{name},attributes=>$_->{attributes},protocol=>$_->{protocol}}} @{$g->{imports}}],
    process_class=>[1,0x40], application_object=>[4,0x24], exports=>[[1,$vis_class]]
);
open my $f,'>:raw',$out or die "$out: $!";
print $f $new->{raw}; close $f;
printf "%s: %d bytes, %d resources, Vis input class and application icon installed\n",$out,length($new->{raw}),scalar @res;

