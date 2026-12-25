cd codigo
D=../data
echo "== B versions of auxiliary L lists"; date
R714=6 nice -n 10 ./geng714B 15 17:17 -D3 $D/BL_r6_h3_e17.D3.g6 2>&1 | grep '>Z'
R714=6 nice -n 10 ./geng714B 15 16:16 -D4 $D/BL_r6_h3_e16.D4.g6 2>&1 | grep '>Z'
R714=5 nice -n 10 ./geng714B 15 23:23 -D4 $D/BL_r5_h5_e23.D4.g6 2>&1 | grep '>Z'
R714=5 nice -n 10 ./geng714B 15 22:22 -D4 $D/BL_r5_h5_e22.D4.g6 2>&1 | grep '>Z'
R714=7 nice -n 10 ./geng714B 19 26:26 -D3 $D/BL_r7_h5_e26.D3.g6 2>&1 | grep '>Z'
R714=7 nice -n 10 ./geng714B 19 25:25 -D4 $D/BL_r7_h5_e25.D4.g6 2>&1 | grep '>Z'
R714=12 nice -n 10 ./geng714B 27 25:25 -D2 $D/BL_r12_h3_e25.D2.g6 2>&1 | grep '>Z'
echo "== method C (11,4,26) Delta=3 input A_r11_h3_e23.D3.g6"; date
nice -n 10 ./ext714 11 3 < $D/A_r11_h3_e23.D3.g6 2>&1 >/dev/null
echo "== B r=12 h=4 e=27 D<=3 (lower bound m_4(12)>=28)"; date
R714=12 nice -n 10 ./geng714B 28 27:27 -D3 $D/B_r12_h4_e27.D3.g6 2>&1 | grep -E '>Z|>S'
echo "== B r=12 h=3 e=24 D<=3 (input list for C)"; date
R714=12 nice -n 10 ./geng714B 27 24:24 -D3 $D/B_r12_h3_e24.D3.g6 2>&1 | grep -E '>Z|>S'
echo "== all done"; date
