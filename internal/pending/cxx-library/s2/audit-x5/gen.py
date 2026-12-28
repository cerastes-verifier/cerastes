import random,sys
random.seed(5)
hd=open(sys.argv[1]).read(); out=sys.argv[2]
atoms=["(1 > 2)","zN < 4","std::is_same_v<int, int>","std::is_same<std::array<int, 1>, std::array<int, 1>>::value","1 <=> 2 != 0","3 >= 2","&operator> != nullptr","&operator>> != nullptr","&operator< != nullptr","&::operator<= != nullptr","'>' != '<'","sizeof(\">>;<\") > zN*0 == false","std::array<int, 2>{{1, 2}}[0] < 3","std::less<int>{}.operator()(1, 2)","std::greater<>{}.template operator()<int, int>(2, 1)","(&zk)->a == 1","zk.*(&KK::a) == 1","static_cast<bool>(zN < 4)","std::integral_constant<int, (8 >> 2)>::value == 2","std::tuple_size<std::tuple<int, std::array<int, (3 > 2)>>>::value == 2","::zN < 9","(zN <:0:> == 0, true)","zar<:0:> < 7","[] { return 1; }() < 2","bool(std::get<0>(std::tuple<int, std::tuple<int>>(1, 2)))","zN <= 4","alignof(std::array<int, 1>) < 9","zk.a < 2","(zN < 4 ? 1 : 0) < 2","noexcept(1 > 0)","sizeof(int) << 1 > 0*(1) == true"]
atoms=[a for a in atoms if "<:0:> ==" not in a and not a.startswith("[]") and not a.startswith("sizeof(\"") and not a.startswith("sizeof(int) <<")]
bad="V(std::to_array({&ex})).index() == 0"
decl="enum { zN = 3 }; struct KK { int a; }; constexpr KK zk = {1}; constexpr int zar[1] = {1}; bool operator>(KK, KK); bool operator>>(KK, KK); bool operator<(KK, KK); bool operator<=(KK, KK);\n"
for n in range(70):
    k=random.randint(1,4); xs=random.sample(atoms,k)
    e=" && ".join(xs[:random.randint(0,k)]+[bad]+[])
    pre=xs[random.randint(0,k-1)]
    e=e if random.random()<.6 else "(%s) && %s"%(pre,e)
    form=random.choice(["typedef std::conjunction<std::bool_constant<%s>, std::allocator<long>>::value_type T;",
      "typedef std::conjunction<std::bool_constant<%s>, std::allocator<long>>::value_type T;",
      "using T = std::conjunction<std::is_same<std::array<int, 1>, std::array<int, 1>>, std::bool_constant<%s>, std::allocator<long>>::value_type;",
      "using T = std::conjunction<std::is_same<int, int>, std::conjunction<std::bool_constant<%s>>, std::allocator<long>>::value_type;"])
    open(f"{out}/z{n:02d}.cpp","w").write(hd+decl+form%e+"\nint f() CERASTES_ENSURES(r, r == 1) { T t = 0; return pk(t); }\nint main() { return f() == 1 ? 0 : 1; }\n")
