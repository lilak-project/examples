void print_help()
{
    auto draw = new LKDrawing(new TH1D("hist","",100,0,100));
    draw -> SetCreateLegend();
    draw -> Draw("?:debug_draw");
    //(new LKDrawingGroup) -> Draw("?");
    //(new LKDataViewer) -> Draw("?");
}
