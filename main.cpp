#include <iostream>
#include <cstring>
#include <vector>
using namespace std;
const int MAX_LENTH = 3000, MAX_WIDTH = 1500, MAXX = 70;
struct Point {
    int x, y;
    Point(int x, int y) {
        this->x = x;
        this->y = y;
    }
    Point() {}
    int getX() const {
        return x;
    }
    void setX(int x) {
        Point::x = x;
    }
    int getY() const {
        return y;
    }
    void setY(int y) {
        Point::y = y;
    }
    void setPoint(int x, int y) {
        this->setX(x);
        this->setY(y);
    }
    void print() {
        printf("(%d,%d)", getX(), getY());
    }
};
struct Product {
    int lenth, width, production_plan;
    double profits;
    int getLenth() const {
        return lenth;
    }
    void setLenth(int lenth) {
        Product::lenth = lenth;
    }
    int getWidth() const {
        return width;
    }
    void setWidth(int width) {
        Product::width = width;
    }
    int getProductionPlan() const {
        return production_plan;
    }
    void setProductionPlan(int productionPlan) {
        production_plan = productionPlan;
    }
    int getProfits() const {
        return profits;
    }
    void setProfits(int profits) {
        Product::profits = profits;
    }
    void setProduct(int lenth, int width) {
        this->lenth = lenth;
        this->width = width;
    }
    void setProduct(int lenth, int width, int production_plan, double profits) {
        this->lenth = lenth;
        this->width = width;
        this->production_plan = production_plan;
        this->profits = profits;
    }
};
Product product[6];
struct Rectangle {
    Point a, b;
    Rectangle() {
        self_check();
    }
    void self_check(){
        if (a.x>b.x)swap(a.x,b.x);
        if (a.y>b.y)swap(a.y,b.y);
    }
    Rectangle(const Point &a, const Point &b) : a(a), b(b) {
        self_check();
    }
    Rectangle(Point a, int x, int y) {
        this->a = a;
        this->b.setX(x);
        this->b.setY(y);
        self_check();
    }
    void setRectangle(int x1, int y1, int x2, int y2) {
        a.x = x1;
        a.y = y1;
        b.x = x2;
        b.y = y2;
        self_check();
    }
    void setRectangle(Point a, Point b) {
        printf("consr---\n");
        this->a = a;
        this->b = b;
        self_check();
    }
    void setRectangle(Point a, int x, int y) {
        this->a = a;
        this->b.setX(x);
        this->b.setY(y);
        self_check();
    }
    void setRectangle(Point a, Product product, const int dirction) {
        this->a = a;
        if (dirction % 4 <= 1) {
            int i = 1, j = 1;
            if (dirction == 4 || dirction == 5)i = -1;
            if (dirction >= 5)j = -1;
            this->b.setX(a.getX() + i * product.getLenth());
            this->b.setY(a.getY() + j * product.getWidth());
        } else {
            int i = 1, j = 1;
            if (dirction == 3 || dirction == 6)j = -1;
            if (dirction >= 5)i = -1;
            this->b.setX(a.getX() + j * product.getWidth());
            this->b.setY(a.getY() + i * product.getLenth());
        }
        self_check();
    }
    const Point &getA() const {
        return a;
    }
    void setA(const Point &a) {
        Rectangle::a = a;
    }
    const Point &getB() const {
        return b;
    }
    void setB(const Point &b) {
        Rectangle::b = b;
    }
    void print() {
        printf("Rectangle\n");
        a.print();
        b.print();
        printf("\n");
    }
    void print(int i) {
        printf("Rectangle %d\n",i);
        a.print();
        b.print();
        printf("\n");
    }
};
Rectangle visit[MAXX];
Rectangle possible_solution[MAXX];
int visit_cnt, possible_solution_cnt;
void print_solution();
int max(int a, int b) {
    return a > b ? a : b;
}
int min(int a, int b) {
    return a < b ? a : b;
}
bool check_inside(Point point) {
    return (0 <= point.getX() && point.getX() <= MAX_LENTH &&
            0 <= point.getY() && point.getY() <= MAX_WIDTH);
}
bool check_inside(Rectangle rectangle) {
    return (check_inside(rectangle.getA()) && check_inside(rectangle.getB()));
}
bool is_intersect(Rectangle a, Rectangle b) {
    return (max(a.getA().getX(), b.getA().getX()) < min(a.getB().getX(), b.getB().getX()) &&
            max(a.getB().getY(), b.getB().getY() < min(a.getB().getY(), b.getB().getY())));
}
inline void init() {
    product[0].setProduct(3000, 1500);
    product[1].setProduct(373, 201, 774, 19.9);
    product[2].setProduct(477, 282, 2153, 23.0);
    product[3].setProduct(406, 229, 1623, 21.0);
    product[4].setProduct(311, 225, 1614, 16.0);
}
bool in(Rectangle array[], Rectangle value) {
    for (int i = 1; i <= visit_cnt; ++i)
        if (is_intersect(array[i], value))
            return true;
    return false;
}
void print_vector(Rectangle rectangle[], int tot) {
    printf("print_vector tot=%d\n",tot);
    if (tot<=0)printf("empty!\n");
    for (int i = 1; i <= tot; ++i)
        rectangle[i].print(i);
    printf("\n");
}
void dfs(int cur, Point nowPoint) {//当前摆放的长方形个数 当前希望摆放长方形的点的
/*    printf("nowPoint:\n");
    nowPoint.print();*/
    // printf("\n");
    if (cur > 61)return;
    static int max_cur = 0;
    if (cur > max_cur) {//保存可能的最优解
        max_cur = cur;
        memset(possible_solution, 0, sizeof(possible_solution));
        memcpy(possible_solution, visit, sizeof(visit));
        possible_solution_cnt = visit_cnt;
    }
    if (!check_inside(nowPoint))return;//出界剪枝
    // printf("cur=%d ", cur);
//    print_vector(visit, visit_cnt);
    Rectangle rectangle;
    for (int i = 1; i <= 1; ++i) {//遍历不同的产品
        for (int j = 1; j <= 8; ++j) {//遍历不同的方向
            rectangle.setRectangle(nowPoint, product[i], j);//生成可能的长方形
            /*printf("possible rectangle:\n");
            rectangle.print();
            printf("\n");*/
            if (check_inside(rectangle)) { //出界剪枝
                if (!in(visit, rectangle)) {//如果此长方形与现有长方形不相交(可行解)
                    /*printf("checked rectangle:\n");
                    rectangle.print();
                    printf("\n");*/
                    visit[++visit_cnt] = rectangle;//标记此长方形
                    dfs(cur + 1, rectangle.getB());//右上角
                    dfs(cur + 1, rectangle.getA());//左下角
                    Point nextPoint(rectangle.getB().getX(), rectangle.getA().getY());
                    dfs(cur + 1, nextPoint);//右下角
                    nextPoint.setPoint(rectangle.getA().getX(), rectangle.getB().getY());//左上角
                    dfs(cur + 1, nextPoint);
                    --visit_cnt;//回溯一步
                }
            }
        }
    }
}
void print_solution() {
    print_vector(possible_solution, possible_solution_cnt);
}
int main() {
    init();
    Point start(0, 0);
    dfs(1, start);
    printf("-------------------------\n");
    print_solution();
   /* Rectangle rectangle;
    Point point(0,0);
    for (int i = 1; i <= 8; ++i) {
        rectangle.setRectangle(point,product[1],i);
        rectangle.print();
    }*/
   /*Point p1(0,0),p2(4,5);
   Rectangle rectangle(p1,p2);
   Rectangle rectangle1(p2,p1);
   printf("%d\n",is_intersect(rectangle,rectangle));
   printf("%d\n",is_intersect(rectangle1,rectangle));
   rectangle.print();
   rectangle1.print();*/

    /*Point p1(3000,1500),p2(4,5);
    Rectangle rectangle(p1,p2);
    Rectangle rectangle1(p2,p1);
    printf("%d\n",check_inside(p1));
    printf("%d\n",check_inside(rectangle));*/

}
