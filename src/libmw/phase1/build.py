#!/usr/bin/env python3
"""Explicit phase1 archive target. No daemon or consensus linkage changes."""
import argparse,os,re,subprocess
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('--prefix',required=True);p.add_argument('-j','--jobs',type=int,default=2);a=p.parse_args();assert 1<=a.jobs<=4
src=Path(__file__).resolve().parents[2];work=src/'libmw/phase1/build';work.mkdir(exist_ok=True);prefix=Path(a.prefix).resolve();zkp=src/'secp256k1-zkp'
names=set()
for f in zkp.rglob('*'):
 if f.suffix in ('.c','.h'):names.update(re.findall(r'\bsecp256k1_[A-Za-z0-9_]+\b',f.read_text(errors='replace')))
header=work/'secp-prefix.h';header.write_text('#pragma once\n'+''.join(f'#define {n} pepemw_{n}\n' for n in sorted(names)))
def run(cmd,cwd):subprocess.run(cmd,cwd=cwd,check=True)
if not (zkp/'configure').exists():run(['bash','autogen.sh'],zkp)
zbuild=work/'zkp';zbuild.mkdir(exist_ok=True)
if not (zbuild/'Makefile').exists():run([str(zkp/'configure'),'--disable-shared','--with-pic','--enable-benchmark=no','--with-bignum=no','--enable-module-generator','--enable-module-recovery','--enable-module-commitment','--enable-module-bulletproof','--enable-module-aggsig','--enable-module-schnorrsig','--enable-module-extrakeys','--enable-experimental','--disable-jni','--disable-openssl-tests','--disable-tests','CFLAGS=-O1 -g0','CPPFLAGS=-include '+str(header)],zbuild)
# The vendored root config header is stale and shadows build/src out of tree.
# Preinclude configure's generated header; its guard prevents the stale copy.
run(['make','-j'+str(a.jobs),'libsecp256k1.la','CPPFLAGS=-include '+str(zbuild/'src/libsecp256k1-config.h')+' -include '+str(header)],zbuild)
incs=[src,src/'libmw/phase1/compat',src/'libmw/include',src/'libmw/deps/crypto/include',src/'libmw/deps/caches/include',src/'libmw/deps/ghc/include',src/'libmw/deps/mio/include',zkp/'include',prefix/'include']
# T7 (wallet port): the wallet Keychain is built too, so every libmw source is built.
files=sorted((src/'libmw/src').rglob('*.cpp'));objects=[];rules=[]
for i,f in enumerate(files):
 obj=work/(f.relative_to(src/'libmw/src').as_posix().replace('/','__')[:-4]+'.o');objects.append(str(obj));rules.append(f'{obj}: {f}\n\t$(CXX) $(FLAGS) -MMD -MP -c {f} -o {obj}\n')
flags='-std=c++14 -O1 -g0 -DHAVE_CONFIG_H -include '+str(header)+' '+' '.join('-I'+str(x) for x in incs)
[o.unlink() for o in list(work.glob('*.o'))+list(work.glob('*.d')) if str(o.with_suffix('.o')) not in objects];(work/'libmw-phase1.a').unlink(missing_ok=True);make=work/'Makefile';make.write_text('CXX=c++\nFLAGS='+flags+'\nall: libmw-phase1.a\nlibmw-phase1.a: '+' '.join(objects)+'\n\tar rcs $@ $^\n'+''.join(rules)+'\n-include '+str(work/'*.d')+'\n')
run(['make','-k','-j'+str(a.jobs)],work)
print('PHASE1_LIBRARY_BUILT',work/'libmw-phase1.a',flush=True)
