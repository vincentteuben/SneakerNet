H='src/resources/images/crown_vector.h'
A='src/apps/app_store/app_store.cpp'
ROWLINE='            if((outline[i].y>y)==(outline[j].y>y))continue;\n            if(count_==Room)'
CROSS='crossings_[count_++]=(outline[j].x-outline[i].x)*(y-outline[i].y)/(outline[j].y-outline[i].y)+outline[i].x;'
JEWEL='''            const auto c=jewels[i];const float dx=x-c.x,dy=y_-c.y;
            if(dx*dx+dy*dy<=c.r*c.r)return i+2;
        }
        return inside?1:0;
    }
private:'''
MUTS=[
 ('row: one end of an edge counts as above at its own height',H,ROWLINE,ROWLINE.replace('(outline[i].y>y)==','(outline[i].y>=y)==')),
 ('row: both ends count as above at their own height',H,ROWLINE,ROWLINE.replace('(outline[i].y>y)==(outline[j].y>y)','(outline[i].y>=y)==(outline[j].y>=y)')),
 ('row: a sample on a crossing counts as left of it',H,'for(int i=0;i<count_;++i)if(x<crossings_[i])inside=!inside;','for(int i=0;i<count_;++i)if(x<=crossings_[i])inside=!inside;'),
 ('row: crossing measured from the other end of the edge',H,CROSS,CROSS.replace('(y-outline[i].y)','(y-outline[j].y)')),
 ('row: crossing starts at the other corner',H,CROSS,CROSS.replace('+outline[i].x;','+outline[j].x;')),
 ('row: crossing slope upside down',H,CROSS,CROSS.replace('(outline[j].x-outline[i].x)','(outline[i].x-outline[j].x)')),
 ('row: last crossing dropped',H,'for(int i=0;i<count_;++i)if(x<crossings_[i])','for(int i=0;i+1<count_;++i)if(x<crossings_[i])'),
 ('row: first crossing dropped',H,'for(int i=0;i<count_;++i)if(x<crossings_[i])','for(int i=1;i<count_;++i)if(x<crossings_[i])'),
 ('row: a full row keeps what fits and says it fits',H,'if(count_==Room){count_=-1;break;}','if(count_==Room){break;}'),
 ('row: a full row is noticed one crossing late',H,'if(count_==Room){count_=-1;break;}','if(count_==Room+1){count_=-1;break;}'),
 ('row: a row that fills exactly is refused',H,'if(count_==Room){count_=-1;break;}','if(count_==Room-1){count_=-1;break;}'),
 ('row: a row without crossings does not fit',H,'bool fits()const{return count_>=0;}','bool fits()const{return count_>0;}'),
 ('row: the fallback swaps x and y',H,'if(!fits())return pocketos_crown::sample(x,y_);','if(!fits())return pocketos_crown::sample(y_,x);'),
 ('row: the fallback answers outside',H,'if(!fits())return pocketos_crown::sample(x,y_);','if(!fits())return 0;'),
 ('row: jewel height taken from x',H,JEWEL,JEWEL.replace('dy=y_-c.y','dy=x-c.y')),
 ('row: jewel rim excluded',H,JEWEL,JEWEL.replace('<=c.r*c.r','<c.r*c.r')),
 ('row: jewel radius not squared',H,JEWEL,JEWEL.replace('<=c.r*c.r','<=c.r')),
 ('row: jewels numbered one too low',H,JEWEL,JEWEL.replace('return i+2;','return i+1;')),
 ('row: gold and outside swapped',H,JEWEL,JEWEL.replace('return inside?1:0;','return inside?0:1;')),
 ('row: third jewel forgotten',H,'for(int i=0;i<3;++i){\n            const auto c=jewels[i];const float dx=x-c.x,dy=y_-c.y;','for(int i=0;i<2;++i){\n            const auto c=jewels[i];const float dx=x-c.x,dy=y_-c.y;'),
 ('row: jewels tested after the gold',H,JEWEL,JEWEL.replace('            const auto c=jewels[i];','            if(!inside)break;const auto c=jewels[i];')),
 ('cache: samples at the left edge of their quarter',H,'return (cell+(sub+0.5f)/4)*64/n;','return (cell+(sub+0.0f)/4)*64/n;'),
 ('cache: five samples a pixel assumed in the place of a sample',H,'return (cell+(sub+0.5f)/4)*64/n;','return (cell+(sub+0.5f)/5)*64/n;'),
 ('cache: the crown is 63 wide',H,'return (cell+(sub+0.5f)/4)*64/n;','return (cell+(sub+0.5f)/4)*63/n;'),
 ('cache: fourth row is the third again',H,'Row(at(y,2)),Row(at(y,3))};','Row(at(y,2)),Row(at(y,2))};'),
 ('cache: rows and columns of the samples swapped',H,'++counts[rows[sy].sample(at(x,sx))];','++counts[rows[sx].sample(at(x,sy))];'),
 ('cache: every sample from the first row',H,'++counts[rows[sy].sample(at(x,sx))];','++counts[rows[0].sample(at(x,sx))];'),
 ('cache: the last row of pixels is skipped',H,'        for(int y=0;y<n;++y){\n          const Row rows[4]','        for(int y=0;y+1<n;++y){\n          const Row rows[4]'),
 ('cache: one row of pixels too many',H,'        for(int y=0;y<n;++y){\n          const Row rows[4]','        for(int y=0;y<=n;++y){\n          const Row rows[4]'),
 ('cache: the last column of pixels is skipped',H,'          for(int x=0;x<n;++x){','          for(int x=0;x+1<n;++x){'),
 ('store: both sample rows are the upper one',A,'pocketos_crown::Row(py+(1+.5f)/2)};','pocketos_crown::Row(py+(0+.5f)/2)};'),
 ('store: every sample from the first row',A,'++counts[rows[sy].sample(px+(sx+.5f)/2)];','++counts[rows[0].sample(px+(sx+.5f)/2)];'),
 ('store: sample columns follow the row number',A,'++counts[rows[sy].sample(px+(sx+.5f)/2)];','++counts[rows[sy].sample(px+(sy+.5f)/2)];'),
 ('store: rows half a pixel low',A,'pocketos_crown::Row(py+(0+.5f)/2),pocketos_crown::Row(py+(1+.5f)/2)};','pocketos_crown::Row(py+(1+.5f)/2),pocketos_crown::Row(py+(2+.5f)/2)};'),
]
