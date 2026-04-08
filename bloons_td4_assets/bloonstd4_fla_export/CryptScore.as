package
{
   import flash.display.MovieClip;
   import flash.events.*;
   
   public class CryptScore extends MovieClip
   {
      
      private var scoreA:int;
      
      private var bullshit1:int;
      
      private var bullshit2:int;
      
      private var bullshit3:int;
      
      private var bullshit4:int;
      
      private var scoreB:int;
      
      public function CryptScore()
      {
         super();
         this.scoreA = Math.round(Math.random() * 13371337 / 10);
         this.bullshit1 = this.scoreA;
         this.bullshit2 = -this.bullshit1;
         this.bullshit3 = 2 * this.bullshit2;
         this.bullshit4 = 2 * this.bullshit3;
         this.scoreB = -this.scoreA;
         addEventListener(Event.ENTER_FRAME,this.randomise);
      }
      
      public function stopHo() : void
      {
         removeEventListener(Event.ENTER_FRAME,this.randomise);
      }
      
      private function randomise(param1:Event) : void
      {
         var _loc2_:int = Math.round(Math.random() * 13371337 / 10) * (2 * Math.round(Math.random()) - 1);
         if(this.scoreA > int.MAX_VALUE * 0.9 || this.scoreB > int.MAX_VALUE * 0.9)
         {
            _loc2_ -= Math.round(int.MAX_VALUE * 0.5);
         }
         this.scoreA += _loc2_;
         this.scoreB -= _loc2_;
      }
      
      public function get value() : int
      {
         return (this.scoreA + this.scoreB) / 2;
      }
      
      public function set value(param1:int) : void
      {
         this.scoreB = -this.scoreA + 2 * param1;
      }
      
      public function add(param1:int) : void
      {
         this.scoreB += 2 * param1;
      }
      
      public function multiply(param1:int) : void
      {
         this.scoreB += (param1 - 1) * (this.scoreA + this.scoreB);
      }
   }
}

