void test_legend_position()
{
    auto top = new LKDrawingGroup();

    int count = 0;
    auto make_drawing = [top,&count](bool auto_legend, int iCorner, TString formula = "1000./(x+1)**(0.8)")
    {
        int n = 25;
        double x1 = 0;
        double x2 = 25;
        auto draw = top -> CreateDrawing(Form("draw_%d",count));
        TString title = (auto_legend?"auto-legend":"my-legend");
        title = title + ", " + (iCorner==-1?"below stat":(iCorner==-2?"root-auto-lg-positioning":Form("corner=%d",iCorner)));
        title = title + ";x;y";
        auto hist = new TH1D(Form("hist_%d",count),title,n,x1,x2); hist -> SetMinimum(0);
        auto graph = new TGraph(); graph -> SetMarkerStyle(24);
        auto f1 = new TF1("f1",formula,x1,x2);
        for (auto i=0; i<n; ++i) {
            double x = hist->GetXaxis()->GetBinCenter(i+1);
            double y = f1->Eval(x);
            for (auto iy=0; iy<y; ++iy) hist -> Fill(x);
            graph -> SetPoint(i,x,gRandom->Gaus(y,y*0.02));
        }
        draw -> Add(hist,"","hist");
        draw -> Add(graph,"p","graph");
        draw -> Add(f1,"l","f1");
        if (auto_legend) draw -> SetCreateLegend();
        else {
            auto lg = new TLegend();
            lg -> AddEntry(hist,"my hist","f");
            lg -> AddEntry(graph,"my graph","p");
            lg -> AddEntry(f1,"my function","l");
            draw -> Add(lg);
        }
        if (iCorner==-1) draw -> SetLegendBelowStats();
        else  {
            draw -> SetOptStat(0);
            if (iCorner>=0) draw -> SetLegendCorner(iCorner);
        }
        count++;
        return draw;
    };

    for (auto i : {-1,0,1}) make_drawing(1,i);
    for (auto i : {-1,0}) make_drawing(0,i);
    for (auto f : {
        "1000./(x+1)**(0.8)",
        "100*x",
        "1000*TMath::Gaus(x,10,2)",
        "120-100*cos((x-5)/2)",
        "120-100*cos((x-5))*TMath::Gaus(x,7,8)",
        "1000*TMath::Landau(x-5)",
        "1000*(TMath::Landau(x-5)+TMath::Landau(x-10))",
        })
        make_drawing(0,-2,f);

    top -> Draw("viewer");
}
