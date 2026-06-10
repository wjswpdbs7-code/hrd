# 온라인 쇼핑 장바구니 프로그램
# 문제
# 온라인 쇼핑몰의 장바구니를 구현하세요.

# 요구사항
# Product 클래스: 상품명, 가격
# DiscountProduct 클래스: Product를 상속받고 할인율 적용
# Cart 클래스: 장바구니 전체를 관리
# 상품 목록은 리스트
# 상품 정보는 딕셔너리
# 상품 이름과 수량은 튜플로 다루기
# 장바구니에서 일부 상품만 슬라이스로 확인
# 총액을 구할 때 반복문 사용
# 가격이 일정 금액 이상이면 조건문으로 무료배송 여부 판단
# 예시 기능
# 상품 추가/삭제
# 할인 가격 계산
# 총 주문 금액 계산
# 무료배송 가능 여부 출력

# class Product:
#     def __init__(self, name, price, prod_info):
#         self.name = name
#         self.price = price
#         self.prod_info = self.prod_info
        

        
# class DiscountProduct(Product): 
    
#     def __init__(self, discount, discount_price):
#         self.discount = discount
#         self.discount_price = discount_price

#     def discount_calc(self, discount, price):
#         self.discount_price = price*((100-discount)/100)

# class Cart:
#     def __str__(self): # 
#         return f"Cart(in_cart={self.in_cart})"
#     def __init__(self, in_cart):
#         self.in_cart = []
#     def add_product(self, in_cart):
#         self.in_cart.append(Product)
#     def remove_product(self):
#         self.in_cart.pop() # 리스트의 마지막 요소 제거 인자를 넣지 않으면 마지막 요소가 제거됨
#     def show_cart(self):
#         print(self.in_cart)# 이경우 객체의 주소값이 출력됨 __str__ 메소드를 오버라이딩해서 객체의 정보를 문자열로 반환하도록 해야함 _str__ 오버라이딩을 어디에 해야할까? 
#     def calculate_total(self): # 
#         total = 0
#         for product in self.in_cart:
#             total += DiscountProduct.discount_price
#         return total
#     def get_info(self, name):
#         self.name
        


# def main():
    
#     customor1 = Cart()

#     apple = Product()
#     banana = DiscountProduct()


    # 현재 장바구니 저장할 변수
    

class Product:
    def __init__(self, name, price):
        self.info = {
            "name": name,
            "price": price
        }

    def get_info(self):
        return self.info

    def get_name(self):
        return self.info["name"]

    def get_price(self):
        return self.info["price"]


class DiscountProduct(Product):
    def __init__(self, name, price, discount_rate):
        super().__init__(name, price)
        self.discount_rate = discount_rate

    def get_discount_price(self):
        return self.get_price() * (1 - self.discount_rate)

    def get_price(self):
        return self.get_discount_price()


class Cart:
    def __init__(self):
        self.products = []   # 상품 목록은 리스트
        self.quantities = []  # 수량도 같이 관리

    def add_product(self, product, quantity):
        # 상품 이름과 수량은 튜플로 다루기
        item = (product, quantity)
        self.products.append(item)

    def remove_product(self, product_name):
        for item in self.products:
            product, quantity = item
            if product.get_name() == product_name:
                self.products.remove(item)
                break

    def show_partial_products(self, start, end):
        return self.products[start:end]

    def total_price(self):
        total = 0
        for item in self.products:   # 반복문 사용
            product, quantity = item
            total += product.get_price() * quantity
        return total

    def check_free_shipping(self, standard=30000):
        total = self.total_price()
        if total >= standard:   # 조건문 사용
            return True
        else:
            return False

    def show_cart(self):
        for item in self.products:
            product, quantity = item
            print(product.get_name(), product.get_price(), quantity)


# -----------------------
# 사용 예시
# -----------------------
def main():
    p1 = Product("사과", 1000)  
    p2 = DiscountProduct("우유", 3000, 0.2)
    p3 = Product("빵", 2500)

    cart = Cart()
    cart.add_product(p1, 2)
    cart.add_product(p2, 1)
    cart.add_product(p3, 3)

    print("장바구니 전체:")
    cart.show_cart()

    print("일부 확인:", cart.show_partial_products(0, 2))
    print("총액:", cart.total_price())
    print("무료배송 여부:", cart.check_free_shipping())
    cart.remove_product("빵")

    print("삭제 후 장바구니:")
    cart.show_cart()

if __name__ == "__main__":
    main()