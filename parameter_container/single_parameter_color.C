void single_parameter_color()
{
    for (auto i : {0,1,2,3,4}) {
        LKParameter parc("example_colors.mac",i);
        cout << parc.GetN() << endl;
        auto vcolor = parc.GetVColor();
        cout << parc.GetName() << endl;
        LKMisc::DrawColors(vcolor);
    }
}
